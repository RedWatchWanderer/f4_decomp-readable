// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"

// @f4 0x1416a6060
namespace ns_hknpCharacterContext_dtor {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hknpCharacterStateManager : public hkReferencedObject
{
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    ~hknpCharacterContext() throw();

    int m_characterType;
    hknpCharacterStateManager* m_stateManager;
};

// src: RTTI (hknpCharacterContext vtable); releases the state manager reference, as in the Havok character context
hknpCharacterContext::~hknpCharacterContext() throw()
{
    m_stateManager->removeReference();
}
}   // namespace ns_hknpCharacterContext_dtor

// @f4 0x1416a60d0
namespace ns_hknpCharacterContext_getState {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int hknpCharacterContext_getState(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace ns_hknpCharacterContext_getState

// @f4 0x1416a60e0
namespace ns_hknpCharacterContext_setState {
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t index);

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[0x2c];
    uint32_t unk50;
};

extern "C" void hknpCharacterContext_setState(Cls* self, uint32_t a, void* b, void* c)
{
    uint32_t edi = self->unk20;
    void* rax = hknpCharacterStateManager_getState(self->unk18, edi);
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Cls*, uint32_t, void*, void*)>(vtbl[8])(rax, self, a, b, c);
    self->unk20 = a;
    self->unk50 = 0;
    void* rax2 = hknpCharacterStateManager_getState(self->unk18, a);
    void** vtbl2 = *reinterpret_cast<void***>(rax2);
    reinterpret_cast<void(*)(void*, Cls*, uint32_t, void*, void*)>(vtbl2[7])(rax2, self, edi, b, c);
}
}   // namespace ns_hknpCharacterContext_setState

// @f4 0x1416a6440
namespace ns_hknpCharacterContext_operator_delete {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long index);

struct Object
{
    uint64_t field00;
    uint16_t field08;
    uint16_t index;
};

class Handler
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void *Process(Object *object, uint32_t index);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void *hknpCharacterContext_operator_delete(Object *object, uint64_t fallback)
{
    uint64_t index = object->index == 0xffff ? fallback : object->index;
    void *context = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler *handler = *reinterpret_cast<Handler **>(static_cast<char *>(context) + 0x58);
    return handler->Process(object, static_cast<uint32_t>(index));
}
}   // namespace ns_hknpCharacterContext_operator_delete

// @f4 0x1416a64a0
namespace ns_hknpCharacterContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterContext_dtor(void* self);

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
    hknpCharacterContext_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterContext_scalar_deleting_dtor
