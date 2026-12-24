// Functions of Havok/behavior/custom/modifier/bseventonfalsetotrue/BSEventOnFalseToTrueModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f676b0
namespace ns_BSEventOnFalseToTrueModifier_ctor_BSEventOnFalseToTrueModifier {
// BSEventOnFalseToTrueModifier copy constructor (src: RTTI vtable names stored). Copies the
// three event slots (enable flag, test flag, event id and payload) and clears the
// per-slot "active last frame" flags.

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();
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
            obj->DeleteThisReferencedObject();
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
    int32_t id;          // +0x00
    hkRefPtr payload;    // +0x08
};

class hkbNode_ctor_hkbNode_ {
public:
    hkbNode_ctor_hkbNode_(const hkbNode_ctor_hkbNode_& o);
    virtual ~hkbNode_ctor_hkbNode_();
    uint8_t unk08[0x28];
    struct Flags { uint64_t bits; void Or(uint64_t m) { bits |= m; } } flags; // +0x30
    uint8_t unk38[0x18];
};

class hkbModifier : public hkbNode_ctor_hkbNode_ {
public:
    hkbModifier(const hkbModifier& o) : hkbNode_ctor_hkbNode_(o) { enable = o.enable; }
    virtual ~hkbModifier();
    bool enable;         // +0x50
};

class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier& o);
    virtual ~BSEventOnFalseToTrueModifier();

    bool enableEvent1;               // +0x58
    bool variableToTest1;            // +0x59
    hkbEventProperty eventToSend1;   // +0x60
    bool enableEvent2;               // +0x70
    bool variableToTest2;            // +0x71
    hkbEventProperty eventToSend2;   // +0x78
    bool enableEvent3;               // +0x88
    bool variableToTest3;            // +0x89
    hkbEventProperty eventToSend3;   // +0x90
    bool slot1ActivatedLastFrame;    // +0xa0
    bool slot2ActivatedLastFrame;    // +0xa1
    bool slot3ActivatedLastFrame;    // +0xa2
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier& o)
    : hkbModifier(o)
{
    enableEvent1 = o.enableEvent1;
    variableToTest1 = o.variableToTest1;
    eventToSend1.id = o.eventToSend1.id;
    eventToSend1.payload.pntr = 0;
    {
        hkReferencedObject* e = o.eventToSend1.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend1.payload.pntr)
            RemoveReference(eventToSend1.payload.pntr);
        eventToSend1.payload.pntr = e;
    }    enableEvent2 = o.enableEvent2;
    variableToTest2 = o.variableToTest2;
    eventToSend2.id = o.eventToSend2.id;
    eventToSend2.payload.pntr = 0;
    {
        hkReferencedObject* e = o.eventToSend2.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend2.payload.pntr)
            RemoveReference(eventToSend2.payload.pntr);
        eventToSend2.payload.pntr = e;
    }    enableEvent3 = o.enableEvent3;
    variableToTest3 = o.variableToTest3;
    eventToSend3.id = o.eventToSend3.id;
    eventToSend3.payload.pntr = 0;
    {
        hkReferencedObject* e = o.eventToSend3.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend3.payload.pntr)
            RemoveReference(eventToSend3.payload.pntr);
        eventToSend3.payload.pntr = e;
    }    flags.Or(2);
    slot1ActivatedLastFrame = false;
    slot2ActivatedLastFrame = false;
    slot3ActivatedLastFrame = false;
}
}   // namespace ns_BSEventOnFalseToTrueModifier_ctor_BSEventOnFalseToTrueModifier
