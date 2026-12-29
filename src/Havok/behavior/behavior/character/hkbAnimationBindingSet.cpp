// Functions of Havok/behavior/behavior/character/hkbAnimationBindingSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141878470
namespace ns_hkbAnimationBindingWithTriggers_ctor {
extern void* hkbAnimationBindingWithTriggers_vftable;

struct Object
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

void hkStringPtr_ctor(void* arg);

Object* hkbAnimationBindingWithTriggers_ctor(Object* object)
{
    object->unk08 = 0xffff0001;
    object->vtable = &hkbAnimationBindingWithTriggers_vftable;
    uint8_t* base = (uint8_t*)object;
    uint64_t* p10 = (uint64_t*)(base + 0x10);
    *p10 = 0;
    *(uint64_t*)(base + 0x18) = 0;
    *(uint32_t*)(base + 0x20) = 0;
    *(uint32_t*)(base + 0x24) = 0x80000000;
    hkStringPtr_ctor(base + 0x28);
    return object;
}
}   // namespace ns_hkbAnimationBindingWithTriggers_ctor

// @f4 0x141878770
namespace ns_hkbAnimationBindingSet_clear {
// hkbAnimationBindingSet::clear
// src: PC_PDB_2019 0x141878770

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
};

class hkbAssetBundle : public hkReferencedObject {
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    void clear();

    hkArray<hkbAssetBundle*> m_assetBundles;                       // 10
    hkArray<hkRefPtr<hkbAnimationBindingWithTriggers> > m_bindings; // 20
};

void hkbAnimationBindingSet::clear()
{
    m_bindings.clear();
    const int numBundles = m_assetBundles.getSize();
    for (int i = 0; i < numBundles; ++i) {
        if (m_assetBundles[i] != 0) {
            m_assetBundles[i]->removeReference();
        }
    }
    m_assetBundles.clear();
}
}   // namespace ns_hkbAnimationBindingSet_clear

// @f4 0x141878870
namespace ns_hkArrayUtil_destruct_hkbAnimationBindingWithTriggers_Trigger {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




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

// src: PC_PDB_2019 0x141878870
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad[0x10];
	RefHolder m_ref;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbAnimationBindingWithTriggers_Trigger

// @f4 0x141878930
namespace ns_hkDebugOnlyMember_hkStringPtr_ctor {
void hkStringPtr_ctor(void*);

void* hkDebugOnlyMember_hkStringPtr_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hkDebugOnlyMember_hkStringPtr_ctor

// @f4 0x1418789a0
namespace ns_hkArray_dtor_hkbAnimationBindingWithTriggers {
// src: PC_PDB_2019 0x1418789a0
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
	char m_head[16];
	hkReferencedObject* m_ref;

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

// src: PC_PDB_2019 0x1418789a0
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
}   // namespace ns_hkArray_dtor_hkbAnimationBindingWithTriggers

// @f4 0x141878a90
namespace ns_hkRefPtr_hkaAnimationBinding_dtor_hkbAnimationBindingSet {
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
}   // namespace ns_hkRefPtr_hkaAnimationBinding_dtor_hkbAnimationBindingSet

// @f4 0x141878af0
namespace ns_hkbAnimationBindingWithTriggers_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAnimationBindingWithTriggers_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbAnimationBindingWithTriggers_operator_delete

// @f4 0x141878b50
namespace ns_hkbAnimationBindingWithTriggers_Trigger_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void operator_delete_BGSAIWorldLocation(Object*);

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

Object* hkbAnimationBindingWithTriggers_Trigger_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbAnimationBindingWithTriggers_Trigger_scalar_deleting_dtor

// @f4 0x141878bd0
namespace ns_hkbAnimationBindingWithTriggers_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAnimationBindingWithTriggers_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbAnimationBindingWithTriggers_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAnimationBindingWithTriggers_scalar_deleting_dtor

// @f4 0x141878c30
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_clearAndDeallocate {


struct hkbAnimationBindingWithTriggers
{
    struct Trigger
    {
        char pad[0x10];
        hkReferencedObject* m_event;   // 0x10

        ~Trigger()
        {
            if (m_event)
                m_event->removeReference();
            m_event = 0;
        }
    };
};

template <typename T>
class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141878c30
template <>
void hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkbAnimationBindingWithTriggers::Trigger* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Trigger();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkbAnimationBindingWithTriggers::Trigger));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_clearAndDeallocate

// @f4 0x141878d10
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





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
    // src: PC_PDB_2019 0x141878d10
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141878d10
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

class hkbAnimationBindingWithTriggers
{
public:
    struct Trigger
    {
        float            m_time;
        hkbEventProperty m_event;
    };
};

template void hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::clear();
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_clear

// @f4 0x141878dc0
namespace ns_hkArray_clearAndDeallocate_Trigger {
// src: PC_PDB_2019 0x141878dc0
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
	char m_head[16];
	hkReferencedObject* m_ref;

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

// src: PC_PDB_2019 0x141878dc0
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
}   // namespace ns_hkArray_clearAndDeallocate_Trigger
