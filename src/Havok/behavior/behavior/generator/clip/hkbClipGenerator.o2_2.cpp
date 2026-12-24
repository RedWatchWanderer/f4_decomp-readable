// Functions of Havok/behavior/behavior/generator/clip/hkbClipGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1418aa030
namespace ns_hkbClipTrigger_ctor_hkFinishLoadedObjectFlag {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hkbClipTrigger_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}
}   // namespace ns_hkbClipTrigger_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418ae060
namespace ns_hkbClipGenerator_deactivateInternal {
struct Object;

struct Object
{
    uint8_t pad0[0x151];
    unsigned char m151; // +0x151
};


void hkbClipGenerator_deactivateInternal(Object* apArg1)
{
    apArg1->m151 = 0;
}
}   // namespace ns_hkbClipGenerator_deactivateInternal

// @f4 0x1418ae070
namespace ns_hkbClipGenerator_checkAtEnd {
struct ScaleObject;

struct SubObject
{
    uint8_t unk00[0x9c];
    float threshold;
};

struct State
{
    uint8_t unk00[0xd0];
    SubObject* subObject;
    uint8_t unkD8[0x68];
    float bound;
    uint8_t unk144[0xc];
    bool active;
};
float hkbClipGenerator_computeSpeed(ScaleObject*);

void hkbClipGenerator_checkAtEnd(State* state)
{
    if (!state->active)
        return;

    float value = hkbClipGenerator_computeSpeed(reinterpret_cast<ScaleObject*>(state));
    float threshold = state->subObject->threshold;
    if (threshold >= state->bound)
        state->active = !(value > 0.0f);
    else
        state->active = (value >= 0.0f);
}
}   // namespace ns_hkbClipGenerator_checkAtEnd

// @f4 0x1418ae0e0
namespace ns_hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation {
struct Obj
{
    void hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation();
};

void Obj::hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation()
{
}
}   // namespace ns_hkbClipGenerator_getNumTracksNumFloatTracksAndAnimation

// @f4 0x1418ae470
namespace ns_getDefaultAnimation {
extern "C" int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkaAnimationBinding_vftable[];
extern "C" void* (*imp_TlsGetValue)(unsigned long);
extern "C" void* hkbAnimationBindingWithTriggers_ctor(void*);
extern "C" void hkStringPtr_ctor_void(void*);
extern "C" void hkaAnimationBinding_setIdentity(void*);
extern "C" void* hkaReferencePoseAnimation_ctor_hkaSkeleton_int_int(void*, void*, int, int);

struct HkRefObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkRefObj* o = (HkRefObj*)p;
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

void* getDefaultAnimation(void* a1, void* a2)
{
    void* result;
    void* p = *(void**)a1;
    void* q = ((void**)p)[20];
    if (q != 0)
    {
        void* r = ((void**)q)[36];
        if (r != 0)
        {
            result = ((void* (*)(void*, void*, void*))(*(void***)r)[4])(r, a1, a2);
            if (result != 0)
            {
                return result;
            }
        }
    }
    void** heap = (void **)(((void**)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))[11]);
    void* mem = ((void* (*)(void*, unsigned __int64))(*(void***)heap)[1])(heap, 0x30);
    void* binding;
    if (mem != 0)
    {
        binding = hkbAnimationBindingWithTriggers_ctor(mem);
    }
    else
    {
        binding = 0;
    }
    void** heap2 = (void **)(((void**)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))[11]);
    void* str = ((void* (*)(void*, unsigned __int64))(*(void***)heap2)[1])(heap2, 0x58);
    if (str != 0)
    {
        *(unsigned __int32*)((char*)str + 8) = 0xffff0001;
        *(void**)str = (void*)hkaAnimationBinding_vftable;
        hkStringPtr_ctor_void((char*)str + 0x10);
        ((unsigned __int64*)str)[3] = 0;
        ((unsigned __int64*)str)[4] = 0;
        ((unsigned __int32*)str)[10] = 0;
        ((unsigned __int32*)str)[11] = 0x80000000;
        ((unsigned __int64*)str)[6] = 0;
        ((unsigned __int32*)str)[14] = 0;
        ((unsigned __int32*)str)[15] = 0x80000000;
        ((unsigned __int64*)str)[8] = 0;
        ((unsigned __int32*)str)[18] = 0;
        ((unsigned __int32*)str)[19] = 0x80000000;
        ((unsigned __int8*)str)[0x50] = 0;
    }
    else
    {
        str = 0;
    }
    void* old = ((void**)binding)[2];
    if (old != 0 && old != str)
    {
        HkRemoveReference(old);
    }
    ((void**)binding)[2] = str;
    hkaAnimationBinding_setIdentity(str);
    void** heap3 = (void **)(((void**)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))[11]);
    void* mem3 = ((void* (*)(void*, unsigned __int64))(*(void***)heap3)[1])(heap3, 0x40);
    void* anim = 0;
    if (mem3 != 0)
    {
        void* base = *(void**)a1;
        void* skel = ((void**)((void**)base)[15])[4];
        anim = hkaReferencePoseAnimation_ctor_hkaSkeleton_int_int(mem3, skel, -1, -1);
    }
    void* bindObj = ((void**)binding)[2];
    void* old2 = ((void**)bindObj)[3];
    if (old2 != 0 && old2 != anim)
    {
        HkRemoveReference(old2);
    }
    ((void**)bindObj)[3] = anim;
    return binding;
}
}   // namespace ns_getDefaultAnimation

// @f4 0x1418ae6c0
namespace ns_hkArrayUtil_constructWithArray_hkbClipTrigger {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value - 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                vfn2();
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbEventPayload : public hkReferencedObject
{
};

struct hkbEventBase
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;

    __declspec(nothrow) hkbEventBase() : m_id(0), m_payload(nullptr) {}

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

class hkbEventProperty : public hkbEventBase
{
public:
    __declspec(nothrow) hkbEventProperty() : hkbEventBase() {}

    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other)
    {
    }
};

typedef signed char hkBool;

struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::constructWithArray<hkbClipTrigger>(
    hkbClipTrigger* t, int n, const hkbClipTrigger* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbClipTrigger(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkbClipTrigger

// @f4 0x1418ae8e0
namespace ns_hkArrayUtil_destruct_hkbClipTrigger {
// src: PC_PDB_2019 0x1418ae8e0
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

class ClipTrigger
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pData;
	char m_pad1[8];

	~ClipTrigger()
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

// src: PC_PDB_2019 0x1418ae8e0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<ClipTrigger>(ClipTrigger* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbClipTrigger

// @f4 0x1418aebf0
namespace ns_hkbClipTrigger_ctor_hkbClipTrigger {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};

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

void* hkbClipTrigger_ctor_hkbClipTrigger(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    int value = apArg2->m8;
    apArg1->m10 = 0;
    apArg1->m8 = value;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    apArg1->m1a = apArg2->m1a;
    return apArg1;
}
}   // namespace ns_hkbClipTrigger_ctor_hkbClipTrigger

// @f4 0x1418aecc0
namespace ns_hkbClipTrigger_ctor_float_hkbEventBase_bool_bool_bool {
struct Object;
struct Object2;

struct Object
{
    float m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

Object* hkbClipTrigger_ctor_float_hkbEventBase_bool_bool_bool(Object* apArg1, float apArg2, Object2* apArg3, unsigned char apArg4, unsigned char apArg5, unsigned char apArg6)
{
    apArg1->m0 = apArg2;
    int value = apArg3->m0;
    apArg1->m10 = 0;
    apArg1->m8 = value;
    void* value3 = apArg3->m8;
    if (apArg3->m8 != 0)
    {
        void* value2 = apArg3->m8;
        HkAddReference(apArg3->m8);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    (&apArg1->m18)[0] = apArg4;
    apArg1->m19 = apArg5;
    apArg1->m1a = apArg6;
    return apArg1;
}
}   // namespace ns_hkbClipTrigger_ctor_float_hkbEventBase_bool_bool_bool

// @f4 0x1418aee00
namespace ns_hkArray_dtor_hkbClipGenerator {
// src: PC_PDB_2019 0x1418aee00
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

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

// src: PC_PDB_2019 0x1418aee00
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	char m_pad[240];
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

// src: PC_PDB_2019 0x1418aee00
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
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
}   // namespace ns_hkArray_dtor_hkbClipGenerator

// @f4 0x1418aee70
namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418aee70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_dtor

// @f4 0x1418aeed0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEventBase { public: int m_id; int m_pad04; hkRefPtr<hkbEventPayload> m_payload; };
class hkbEventProperty : public hkbEventBase {};
class hkbClipTrigger {
public:
    float m_localTime;            // 00
    int m_pad04;
    hkbEventProperty m_event;     // 08 (payload 10)
    bool m_relativeToEndOfClip;   // 18
    bool m_acyclic;
    bool m_isAnnotation;
};

// src: PC_PDB_2019 0x1418aeed0
template <>
hkArray<hkbClipTrigger, hkContainerHeapAllocator>::~hkArray() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_dtor

// @f4 0x1418aefd0
namespace ns_hkRefPtr_hkaDefaultAnimationControl_dtor {
// src: reasoned - Havok-style reference counted object (count in the low half of +8,
// memory size in the high half; size 0 = not heap owned, never released).
class hkReferencedObject
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x1418aefd0
template <>
hkRefPtr<hkaDefaultAnimationControl>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkaDefaultAnimationControl_dtor
