// Functions of bshavok/bhkCharacterProxy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141e1cda0
namespace ns_hknpBSCharacterProxy_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
    uint8_t pad40[0xf8];
    unsigned char m138; // +0x138
};


extern unsigned char hknpBSCharacterProxy_vftable[];
void hknpCharacterProxy_dtor(Object*);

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

void hknpBSCharacterProxy_dtor(Object* apArg1)
{
    void* value = apArg1->m38;
    apArg1->m0 = hknpBSCharacterProxy_vftable;
    if (value != 0)
    {
        if (apArg1->m138 != 0)
        {
            apArg1->m138 = 0;
        }
        HkRemoveReference(value);
        apArg1->m38 = 0;
    }
    apArg1->m30 = 0x7fffffff;
    hknpCharacterProxy_dtor(apArg1);
}
}   // namespace ns_hknpBSCharacterProxy_dtor

// @f4 0x141e1ce60
namespace ns_bhkCharacterProxy_dtor {
// Base of the engine's reference-counted objects; the destructor keeps the
// live-object count.  src: shared symbol map (??_7NiRefObject@@6B@)
extern uint32_t NiRefObject_ms_uiObjects;
extern "C" long _InterlockedDecrement(long volatile* value);
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

class NiRefObject {
public:
    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    }

    uint32_t m_uiRefCount;   // +0x08
};

// A physics object that takes part in reference counting: the low half of the
// word at +0x08 is the number of owning references, the high half is zero for
// an object that is not tracked.  src: reasoned name (the atomics and the
// initial value 0xffff0001 the constructor writes)
class hkReferencedObject {
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Destroy();

    union RefCountWord {
        uint32_t value;   // +0x08 the word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0a zero when the object is not tracked
        };
    };

    RefCountWord refCount;   // +0x08
};

// The owning pointer the character side keeps on a physics object. Clearing it
// drops the reference; the object is destroyed with the last one.  src: reasoned
// name (the atomics; the shared symbol map's NiRefObjectPtr)
class NiRefObjectPtr {
public:
    ~NiRefObjectPtr() throw() { Clear(); }

    void Clear()
    {
        hkReferencedObject* object = m_pObject;
        if (object != 0 && object->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = object->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&object->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                object->Destroy();
        }
        m_pObject = 0;
    }

    hkReferencedObject* m_pObject;   // +0x00
};

void bhkCharacterPointCollector_dtor(void* collector);
extern uint32_t bhkCharacterProxy_iCount;

// The collector that gathers the character's contacts.  src: reasoned name
// (it is destroyed from the character proxy and its own body releases the
// contacts it holds)
class bhkCharacterPointCollector {
public:
    ~bhkCharacterPointCollector() throw() { bhkCharacterPointCollector_dtor(this); }

    uint64_t m_words[160];
};

// The character shape proxy the controller keeps: the physics proxy object it
// drives and the point collector for its contacts.
// src: RTTI (??_7bhkCharacterProxy@@6B@)
class bhkCharacterProxy : public NiRefObject {
public:
    ~bhkCharacterProxy() throw();

    NiRefObjectPtr m_characterProxy;         // +0x10
    uint64_t m_unk18;                        // +0x18
    bhkCharacterPointCollector m_collector;  // +0x20
};

bhkCharacterProxy::~bhkCharacterProxy()
{
    m_characterProxy.Clear();
    --bhkCharacterProxy_iCount;
}
}   // namespace ns_bhkCharacterProxy_dtor

// @f4 0x142b14ce0
namespace ns_init_bhkCharacterProxy_ms_RTTI {
// Runtime class information of the Ni object system (NiRTTI): name and parent.
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI bhkCharacterProxy_ms_RTTI;
extern NiRTTI NiObject_ms_RTTI;

void NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// Dynamic initializer: the class information of bhkCharacterProxy.
void init_bhkCharacterProxy_ms_RTTI()
{
    NiRTTI_ctor(&bhkCharacterProxy_ms_RTTI, "bhkCharacterProxy", &NiObject_ms_RTTI);
}
}   // namespace ns_init_bhkCharacterProxy_ms_RTTI

// @f4 0x142b14d00
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterProxy {
extern float fHk2BSScaleSC_bhkCharacterProxy;
extern float fBS2HkScaleSC_bhkCharacterProxy;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterProxy()
{
    fBS2HkScaleSC_bhkCharacterProxy = 1.0f / fHk2BSScaleSC_bhkCharacterProxy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterProxy

// @f4 0x142b14d20
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterProxy {
extern float fBS2HkScaleSC_bhkCharacterProxy;
extern float vBS2HkScaleSC_bhkCharacterProxy;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterProxy;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterProxy;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterProxy()
{
	vBS2HkScaleSC_bhkCharacterProxy = fBS2HkScaleSC_bhkCharacterProxy;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterProxy = fBS2HkScaleSC_bhkCharacterProxy;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterProxy = fBS2HkScaleSC_bhkCharacterProxy;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterProxy
