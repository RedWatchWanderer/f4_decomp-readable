// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141ee4010
namespace ns_hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag {
typedef int8_t hkInt8;
typedef int16_t hkInt16;

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    hkArray(hkFinishLoadedObjectFlag) {}

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkbVariableBindingSet;
class hkbBindable;

class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet*                     m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    bool                                       m_areBindablesCached;
    bool                                       m_hasEnableChanged;
};

enum hkbNodeType
{
    HKB_NODE_TYPE_HAND_IK_MODIFIER = 0x67
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    uint64_t    m_userData;
    const char* m_name;
    hkInt16     m_id;
    hkInt8      m_cloneState;
    hkInt8      m_type;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool     m_enable;
    uint8_t  unk49;
    uint64_t unk50;
};

namespace hkbBlendCurveUtils
{
    enum BlendCurve
    {
        BLEND_CURVE_SMOOTH = 0
    };
}

class hkbHandIkModifier : public hkbModifier
{
public:
    struct Hand;
    struct InternalHandData;

    hkbHandIkModifier(hkFinishLoadedObjectFlag flag);

    hkArray<Hand, hkContainerHeapAllocator>                 m_hands;
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char>     m_fadeInOutCurve;
    hkArray<InternalHandData, hkContainerHeapAllocator>     m_internalHandData;
};

// src: PC_PDB_2019 0x141ee4010
hkbHandIkModifier::hkbHandIkModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_hands(flag)
    , m_internalHandData()
{
    if (flag.m_finishing)
    {
        m_type = HKB_NODE_TYPE_HAND_IK_MODIFIER;
    }
}
}   // namespace ns_hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee4160
namespace ns_hkArrayUtil_destruct_hkbHandIkModifier_Hand {
void hkStringPtr_dtor(void* entry);

struct Entry {
    char unk00[0x60];
};

struct Table {
    char unk00[0x58];
    Entry entries[1];
};

void hkArrayUtil_destruct_hkbHandIkModifier_Hand(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbHandIkModifier_Hand

// @f4 0x141ee42f0
namespace ns_hkbHandIkModifier_Hand_ctor_hkbHandIkModifier_Hand {
// src: PC_PDB_2019 0x141ee42f0 (declaration types; members are read and written at byte offsets)

void hkStringPtr_ctor_hkStringPtr(uint8_t*, uint8_t*);

uint64_t hkbHandIkModifier_Hand_ctor_hkbHandIkModifier_Hand(uint8_t* a0, uint8_t* a1)
{
    *(__m128*)(a0) = *(__m128*)(a1);
    *(__m128*)((a0 + 0x58) - 0x48) = *(__m128*)((a1 + 0x58) - 0x48);
    *(__m128*)((a0 + 0x58) - 0x38) = *(__m128*)((a1 + 0x58) - 0x38);
    *(__m128*)((a0 + 0x58) - 0x28) = *(__m128*)((a1 + 0x58) - 0x28);
    *(uint32_t*)((a0 + 0x58) - 0x18) = *(uint32_t*)((a1 + 0x58) - 0x18);
    *(uint32_t*)((a0 + 0x58) - 0x14) = *(uint32_t*)((a1 + 0x58) - 0x14);
    *(uint16_t*)((a0 + 0x58) - 0x10) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0x10);
    *(uint16_t*)((a0 + 0x58) - 0xe) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0xe);
    *(uint16_t*)((a0 + 0x58) - 0xc) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0xc);
    *(uint16_t*)((a0 + 0x58) - 0xa) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0xa);
    *(uint16_t*)((a0 + 0x58) - 0x8) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0x8);
    *(uint8_t*)((a0 + 0x58) - 0x6) = (uint8_t)*(uint8_t*)((a1 + 0x58) - 0x6);
    *(uint8_t*)((a0 + 0x58) - 0x5) = (uint8_t)*(uint8_t*)((a1 + 0x58) - 0x5);
    hkStringPtr_ctor_hkStringPtr((a0 + 0x58), (a1 + 0x58));
    return (uint64_t)a0;
}
}   // namespace ns_hkbHandIkModifier_Hand_ctor_hkbHandIkModifier_Hand

// @f4 0x141ee4390
namespace ns_hkArray_hkbHandIkModifier_Hand_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141ee4390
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbHandIkModifier
{
	struct Hand
	{
	public:
		char m_head[88];
		hkStringPtr m_member;

		~Hand() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ee4390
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
template hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbHandIkModifier_Hand_hkContainerHeapAllocator_dtor

// @f4 0x141ee4530
namespace ns_hkbHandIkModifier_InternalHandData_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};


extern unsigned char hkBaseObject_vftable[];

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

void* hkbHandIkModifier_InternalHandData_dtor(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        HkRemoveReference(apArg1->m48);
    }
    apArg1->m48 = 0;
    apArg1->m30 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbHandIkModifier_InternalHandData_dtor

// @f4 0x141ee46f0
namespace ns_hkbHandIkModifier_operator_new {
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

void hkbHandIkModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbHandIkModifier_operator_new

// @f4 0x141ee4720
namespace ns_hkbHandIkModifier_InternalHandData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkModifier_InternalHandData_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x80));
  }
  return;
}
}   // namespace ns_hkbHandIkModifier_InternalHandData_operator_delete

// @f4 0x141ee4760
namespace ns_hkbHandIkModifier_operator_delete {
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

void hkbHandIkModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbHandIkModifier_operator_delete

// @f4 0x141ee49e0
namespace ns_hkbHandIkModifier_Hand_operator_assign {
// src: PC_PDB_2019 0x141ee49e0 (declaration types; members are read and written at byte offsets)

uint8_t* hkStringPtr_operator_assign_hkStringPtr(uint8_t*, uint8_t*);

uint8_t* hkbHandIkModifier_Hand_operator_assign(uint8_t* self, uint8_t* a1)
{
    *(__m128*)(self) = *(__m128*)(a1);
    *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x48) = *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x48);
    *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x38) = *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x38);
    *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x28) = *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x28);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x18) = *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x18);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x14) = *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x14);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x10) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x10);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0xe) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0xe);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0xc) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0xc);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0xa) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0xa);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x8) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x8);
    *(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x6) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x6);
    *(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x5) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x5);
    hkStringPtr_operator_assign_hkStringPtr((uint8_t*)((uint64_t)self + (uint64_t)0x58), (uint8_t*)((uint64_t)a1 + (uint64_t)0x58));
    return self;
}
}   // namespace ns_hkbHandIkModifier_Hand_operator_assign

// @f4 0x141ee4a90
namespace ns_hkbHandIkModifier_InternalHandData_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

Object* hkbHandIkModifier_InternalHandData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        HkRemoveReference(apArg1->m48);
    }
    apArg1->m48 = 0;
    apArg1->m30 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m58->vf2(apArg1, 0x80);
    }
    return apArg1;
}
}   // namespace ns_hkbHandIkModifier_InternalHandData_scalar_deleting_dtor

// @f4 0x141ee4b30
namespace ns_hkbHandIkModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkModifier_dtor(void* self);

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
    hkbHandIkModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkModifier_scalar_deleting_dtor

// @f4 0x141ee4b90
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clearAndDeallocate {
// src: PC_PDB_2019 0x141ee4b90
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Hand
{
	char m_pad[0x58];
	hkStringPtr m_str;

	~Hand() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ee4b90
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Hand>;
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clearAndDeallocate

// @f4 0x141ee4d00
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_reserve {
struct HashSlot_141ee0a60;
struct HashTable_141ee0a60;

struct HashSlot_141ee4d00
{
    uint32_t value;
};

struct HashTable_141ee4d00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ee0a60*, void*, HashTable_141ee0a60*, int, int);

HashSlot_141ee4d00* hkArrayBase_hkbHandIkModifier_Hand_reserve(HashTable_141ee4d00* table, HashSlot_141ee4d00* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141ee0a60*>(slot), key, reinterpret_cast<HashTable_141ee0a60*>(table), capacity, 0x60);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_reserve

// @f4 0x141ee4d50
namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_reserve {
struct HashSlot_141ee0a60;
struct HashTable_141ee0a60;

struct HashSlot_141ee4d50
{
    uint32_t value;
};

struct HashTable_141ee4d50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ee0a60*,void*,HashTable_141ee0a60*,int,int);

HashSlot_141ee4d50* hkArrayBase_hkbHandIkModifier_InternalHandData_reserve(HashTable_141ee4d50* table, HashSlot_141ee4d50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ee0a60*)slot, key, (HashTable_141ee0a60*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_reserve

// @f4 0x141ee4ef0
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clear {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkStringPtr
{
    uint8_t unknown000[8];
    ~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        uint8_t unknown000[0x58];
        hkStringPtr unknown058;
    };
}

template <class T>
class hkArrayBase
{
public:
    T* data;
    int count;
};

void hkArrayBase_hkbHandIkModifier_Hand_clear(hkArrayBase<hkbHandIkDriverInfo::Hand>* object)
{
    hkbHandIkDriverInfo::Hand* items = object->data;
    for (int index = object->count - 1; index >= 0; --index)
        items[index].unknown058.~hkStringPtr();
    object->count = 0;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clear
