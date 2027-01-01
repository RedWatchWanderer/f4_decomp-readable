// Functions of Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f66700  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.cpp:54
// BSDistTriggerModifier copy constructor (src: RTTI vtable names stored). Copies the
// target position, distances and the trigger event.

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

static inline void AddReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old + 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
    }
}

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->deleteThisReferencedObject();
    }
}

struct hkRefPtr {
    hkReferencedObject* pntr;
    void operator=(const hkRefPtr& o)
    {
        hkReferencedObject* e = o.pntr;
        if (e)
            AddReference(e);
        if (pntr)
            RemoveReference(pntr);
        pntr = e;
    }
};

struct hkbEventProperty {
    int32_t m_id;          // +0x00
    hkRefPtr m_payload;    // +0x08
};

class hkbNode_ctor_ {
public:
    hkbNode_ctor_(const hkbNode_ctor_& o);
    virtual ~hkbNode_ctor_();
    uint8_t unk08[0x28];
    struct Flags { uint64_t bits; void Or(uint64_t m) { bits |= m; } } flags; // +0x30
    uint8_t unk38[0x18];
};

class hkbModifier : public hkbNode_ctor_ {
public:
    hkbModifier(const hkbModifier& o) : hkbNode_ctor_(o) { enable = o.enable; }
    virtual ~hkbModifier();
    bool enable;         // +0x50
};

class BSDistTriggerModifier : public hkbModifier {
public:
    BSDistTriggerModifier(const BSDistTriggerModifier& o);
    virtual ~BSDistTriggerModifier();

    uint8_t unk58[0x8];
    __m128 m_targetPosition;           // +0x60
    float m_distance;                  // +0x70
    float m_distanceTrigger;           // +0x74
    hkbEventProperty m_triggerEvent;   // +0x78
};

BSDistTriggerModifier::BSDistTriggerModifier(const BSDistTriggerModifier& mod)
    : hkbModifier(mod)
{
    m_targetPosition = mod.m_targetPosition;
    m_distance = mod.m_distance;
    m_distanceTrigger = mod.m_distanceTrigger;
    m_triggerEvent.m_id = mod.m_triggerEvent.m_id;
    m_triggerEvent.m_payload.pntr = 0;
    {
        hkReferencedObject* e = mod.m_triggerEvent.m_payload.pntr;
        if (e)
            AddReference(e);
        if (m_triggerEvent.m_payload.pntr)
            RemoveReference(m_triggerEvent.m_payload.pntr);
        m_triggerEvent.m_payload.pntr = e;
    }
    flags.Or(1);
}
