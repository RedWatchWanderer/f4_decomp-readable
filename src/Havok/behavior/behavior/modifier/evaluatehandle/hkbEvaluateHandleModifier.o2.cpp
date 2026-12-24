// Functions of Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed3430
namespace ns_hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ed3430

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    hkReferencedObject(hkFinishLoadedObjectFlag)
    {
        m_memSizeAndFlags = 0xffff;
        m_referenceCount = 1;
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    hkRefPtr(hkFinishLoadedObjectFlag) {}
};

class hkLocalFrame;
class hkpRigidBody;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    hkRefPtr<hkLocalFrame> m_frame;
    hkpRigidBody* m_rigidBody;
    hkbCharacter* m_character;
    int m_animationBoneIndex;

    hkbHandle(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
        , m_frame(flag)
    {
    }
};

class hkbBindable : public hkReferencedObject
{
public:
    unsigned char m_bindablePad[0x30];

    hkbBindable(hkFinishLoadedObjectFlag flag);
};

class hkbNode : public hkbBindable
{
public:
    unsigned char m_nodePad[0x03];
    unsigned char m_type;
    unsigned char m_nodeTail[0x04];

    hkbNode(hkFinishLoadedObjectFlag flag);
};

class hkbModifier : public hkbNode
{
public:
    unsigned char m_modifierPad[0x10];

    hkbModifier(hkFinishLoadedObjectFlag flag)
        : hkbNode(flag)
    {}
};

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
    hkRefPtr<hkbHandle> m_handle;
    unsigned char m_midPad[0x30];
    hkbHandle m_oldHandle;
    unsigned char m_tail[0x30];

    hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag);
};

hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_handle(flag)
    , m_oldHandle(flag)
{
    m_oldHandle.m_rigidBody = nullptr;
    if (flag.m_finishing)
    {
        m_type = 0x5d;
    }
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed34d0
namespace ns_hkRefPtr_hkbHandle_dtor {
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
}   // namespace ns_hkRefPtr_hkbHandle_dtor

// @f4 0x141ed3530
namespace ns_hkbEvaluateHandleModifier_operator_new {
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

void hkbEvaluateHandleModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbEvaluateHandleModifier_operator_new

// @f4 0x141ed3560
namespace ns_hkbEvaluateHandleModifier_operator_delete {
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

void hkbEvaluateHandleModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEvaluateHandleModifier_operator_delete

// @f4 0x141ed35b0
namespace ns_hkRefPtr_hkbHandle_operator_assign {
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

// src: PC_PDB_2019 0x141ed35b0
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
}   // namespace ns_hkRefPtr_hkbHandle_operator_assign

// @f4 0x141ed3670
namespace ns_hkbEvaluateHandleModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbEvaluateHandleModifier_dtor(void* self);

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
    hkbEvaluateHandleModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEvaluateHandleModifier_scalar_deleting_dtor
