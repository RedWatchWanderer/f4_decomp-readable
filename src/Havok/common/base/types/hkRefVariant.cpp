// Functions of Havok/common/base/types/hkRefVariant in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1ea0
namespace ns_hkRefVariant_ctor_hkVariant {
struct Object {
    uint64_t unk00;
    uint16_t refCount;
    uint16_t flags;
};

struct RefPtr {
    Object* object;
};

RefPtr* hkRefVariant_ctor(RefPtr* self, Object** source)
{
    Object* incoming = *source;

    if (incoming == 0 || incoming->flags == 0)
    {
        self->object = incoming;
        return self;
    }

    while (true)
    {
        uint32_t oldValue = *(uint32_t*)&incoming->refCount;
        uint32_t newValue = oldValue ^ (((oldValue + 1) ^ oldValue) & 0xffffu);
        if (_InterlockedCompareExchange((long*)&incoming->refCount, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }

    self->object = incoming;
    return self;
}
}   // namespace ns_hkRefVariant_ctor_hkVariant

// @f4 0x1418e1ef0
namespace ns_hkRefVariant_ctor_void_hkClass {
class hkClass;

// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

// A variant holding a reference to a Havok object.
class hkRefVariant
{
public:
	hkRefVariant(void* o, hkClass const* k);  // src: PC_PDB_2019 0x1418e1ef0

	hkReferencedObject* m_object;  // 00
};

hkRefVariant::hkRefVariant(void* o, hkClass const* k)
{
	if (o && static_cast<hkReferencedObject*>(o)->getMemorySizeAndFlags() != 0) {
		static_cast<hkReferencedObject*>(o)->addReference();
		m_object = static_cast<hkReferencedObject*>(o);
	} else {
		m_object = static_cast<hkReferencedObject*>(o);
	}
}
}   // namespace ns_hkRefVariant_ctor_void_hkClass

// @f4 0x1418e1f40
namespace ns_hkRefVariant_set {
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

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

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e1f40
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefVariant_set

// @f4 0x1418e1fd0
namespace ns_hkRefVariant_getClass {
// src: PC_PDB_2019 0x1418e1fd0

class hkClassTypeRegistry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual const void* GetClassOf(const void* type);   // +0x30
};

extern hkClassTypeRegistry* hkSingleton_hkVtableClassRegistry_s_instance;

class hkRefVariant
{
public:
    const void* getClass() const;

    const void* m_pType;   // +0x00
};

const void* hkRefVariant::getClass() const
{
    if (m_pType)
        return hkSingleton_hkVtableClassRegistry_s_instance->GetClassOf(m_pType);
    return 0;
}
}   // namespace ns_hkRefVariant_getClass
