// Functions of Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef0f80
namespace ns_hkbModifierWrapper_ctor_hkbNodeType {
// src: PC_PDB_2019 0x141ef0f80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char hkbModifierWrapper_vftable[];

void* hkbNode_ctor_hkbNodeType(void* self, hkbNodeType);

class hkbModifierWrapper
{
protected:
    hkbModifierWrapper(hkbNodeType);

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
    struct { uint64_t unk00; } m_modifier;   // 58 hkRefPtr<hkbModifier>
};

hkbModifierWrapper::hkbModifierWrapper(hkbNodeType nodeType)
{
    hkbNode_ctor_hkbNodeType(this, nodeType);
    unk50 = (uint8_t)0x1;
    ((void**)this)[0] = (void*)hkbModifierWrapper_vftable;
    m_modifier.unk00 = 0;
}
}   // namespace ns_hkbModifierWrapper_ctor_hkbNodeType

// @f4 0x141ef0fc0
namespace ns_hkbModifierWrapper_ctor {
class hkBaseObject {
public:
    virtual void* DeleteThis(uint32_t flags);
};

class hkReferencedObject : public hkBaseObject {
public:
    // Low 16 bits: reference count; high 16 bits: memory size (0 = not reference counted).
    union RefWord {
        uint32_t raw;
        struct {
            uint32_t count : 16;
            uint32_t memSize : 16;
        } bits;
    };
    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        } m_parts;
    };

    void addReference() const {
        if (m_parts.m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                RefWord word;
                word.raw = m_memSizeAndRefCount;
                oldValue = static_cast<long>(word.raw);
                word.bits.count = word.bits.count + 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount)), newValue,
                                                 oldValue) != oldValue);
        }
    }
};

template <class T> class hkRefPtr {
public:
    hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }

    T* m_pntr;
};

struct hkArrayHeader {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

class hkbBindable : public hkReferencedObject {
public:
    void* m_variableBindingSet;   // +0x10
    hkArrayHeader m_cachedBindables; // +0x18
    bool m_areBindablesCached;    // +0x28
    bool m_hasEnableChanged;      // +0x29
};

class hkbNode : public hkbBindable {
public:
    uint64_t m_userData; // +0x30
    const char* m_name;  // +0x38
    int16_t m_id;        // +0x40
    int8_t m_cloneState; // +0x42
    int8_t m_type;       // +0x43
    void* m_nodeInfo;    // +0x48

protected:
    hkbNode(const hkbNode& node);
};

class hkbModifier : public hkbNode {
public:
    bool m_enable;           // +0x50
    bool m_padModifier[3];   // +0x51

protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod) { m_enable = mod.m_enable; }
};

class hkbModifierWrapper : public hkbModifier {
public:
    hkRefPtr<hkbModifier> m_modifier; // +0x58

protected:
    hkbModifierWrapper(const hkbModifierWrapper& mod);
};

// Copies the wrapper, taking a new reference on the wrapped modifier.
hkbModifierWrapper::hkbModifierWrapper(const hkbModifierWrapper& mod) // src: PC_PDB_2019 0x141ef0fc0
    : hkbModifier(mod), m_modifier(mod.m_modifier) {}
}   // namespace ns_hkbModifierWrapper_ctor

// @f4 0x141ef1050
namespace ns_hkbModifierWrapper_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
};


extern unsigned char hkbModifierWrapper_vftable[];
void hkbNode_dtor(void*);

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

void hkbModifierWrapper_dtor(Object* apArg1)
{
    apArg1->m0 = hkbModifierWrapper_vftable;
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbModifierWrapper_dtor

// @f4 0x141ef10c0
namespace ns_hkbModifierWrapper_isValid {
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbModifierWrapper_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x58) == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(argument3), (uint64_t)("You must provide a child modifier."));
    return 0;
  }
  return 1;
}
}   // namespace ns_hkbModifierWrapper_isValid

// @f4 0x141ef10f0
namespace ns_hkbModifierWrapper_cloneNode {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbModifierWrapper_cloneNode();
};

int BGSActionData::hkbModifierWrapper_cloneNode() {
    return 0;
}
}   // namespace ns_hkbModifierWrapper_cloneNode

// @f4 0x141ef1100
namespace ns_hkbModifierWrapper_setModifier {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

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
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbModifier : public hkReferencedObject
{
};

class hkbModifierWrapper : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* modifier);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141ef1100
void hkbModifierWrapper::setModifier(hkbModifier* modifier)
{
    m_modifier = modifier;
}
}   // namespace ns_hkbModifierWrapper_setModifier
