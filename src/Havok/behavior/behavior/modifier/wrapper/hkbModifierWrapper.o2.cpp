// Functions of Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>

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
namespace ns_hkbModifierWrapper_ctor_hkbModifierWrapper {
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
}   // namespace ns_hkbModifierWrapper_ctor_hkbModifierWrapper
