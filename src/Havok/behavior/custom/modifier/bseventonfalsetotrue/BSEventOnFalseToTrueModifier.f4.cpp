// Functions of Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f676b0  Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier.cpp:77
// BSEventOnFalseToTrueModifier copy constructor (src: RTTI vtable names stored). Copies the
// three event slots (enable flag, test flag, event id and payload) and clears the
// per-slot "active last frame" flags.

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

class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier& o);
    virtual ~BSEventOnFalseToTrueModifier();

    bool m_bEnableEvent1;               // +0x58
    bool m_bVariableToTest1;            // +0x59
    hkbEventProperty m_EventToSend1;   // +0x60
    bool m_bEnableEvent2;               // +0x70
    bool m_bVariableToTest2;            // +0x71
    hkbEventProperty m_EventToSend2;   // +0x78
    bool m_bEnableEvent3;               // +0x88
    bool m_bVariableToTest3;            // +0x89
    hkbEventProperty m_EventToSend3;   // +0x90
    bool m_bSlot1ActivatedLastFrame;    // +0xa0
    bool m_bSlot2ActivatedLastFrame;    // +0xa1
    bool m_bSlot3ActivatedLastFrame;    // +0xa2
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier& arToCopy)
    : hkbModifier(arToCopy)
{
    m_bEnableEvent1 = arToCopy.m_bEnableEvent1;
    m_bVariableToTest1 = arToCopy.m_bVariableToTest1;
    m_EventToSend1.m_id = arToCopy.m_EventToSend1.m_id;
    m_EventToSend1.m_payload.pntr = 0;
    {
        hkReferencedObject* e = arToCopy.m_EventToSend1.m_payload.pntr;
        if (e)
            AddReference(e);
        if (m_EventToSend1.m_payload.pntr)
            RemoveReference(m_EventToSend1.m_payload.pntr);
        m_EventToSend1.m_payload.pntr = e;
    }    m_bEnableEvent2 = arToCopy.m_bEnableEvent2;
    m_bVariableToTest2 = arToCopy.m_bVariableToTest2;
    m_EventToSend2.m_id = arToCopy.m_EventToSend2.m_id;
    m_EventToSend2.m_payload.pntr = 0;
    {
        hkReferencedObject* e = arToCopy.m_EventToSend2.m_payload.pntr;
        if (e)
            AddReference(e);
        if (m_EventToSend2.m_payload.pntr)
            RemoveReference(m_EventToSend2.m_payload.pntr);
        m_EventToSend2.m_payload.pntr = e;
    }    m_bEnableEvent3 = arToCopy.m_bEnableEvent3;
    m_bVariableToTest3 = arToCopy.m_bVariableToTest3;
    m_EventToSend3.m_id = arToCopy.m_EventToSend3.m_id;
    m_EventToSend3.m_payload.pntr = 0;
    {
        hkReferencedObject* e = arToCopy.m_EventToSend3.m_payload.pntr;
        if (e)
            AddReference(e);
        if (m_EventToSend3.m_payload.pntr)
            RemoveReference(m_EventToSend3.m_payload.pntr);
        m_EventToSend3.m_payload.pntr = e;
    }    flags.Or(2);
    m_bSlot1ActivatedLastFrame = false;
    m_bSlot2ActivatedLastFrame = false;
    m_bSlot3ActivatedLastFrame = false;
}
