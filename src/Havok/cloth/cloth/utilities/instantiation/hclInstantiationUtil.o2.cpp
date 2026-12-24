// Functions of Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141e18c10
namespace ns_hclInstantiationUtil_instantiateBuffers {
// hclInstantiationUtil_instantiateBuffers: walks the buffer definitions of a cloth setup and creates a runtime
// buffer for each one by its type; unknown types report an error.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" const char string_2292[];
extern "C" const char string_2305[];

class RefObject {
public:
    virtual ~RefObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();
    union {
        uint32_t sizeAndCount;  // +0x08
        struct {
            uint16_t refCount;  // +0x08
            uint16_t memSize;   // +0x0a
        };
    };
};

struct ResultFlag {
    char value;
    ResultFlag() {}
};

class BufferDef {
public:
    virtual ~BufferDef();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual ResultFlag Accept(RefObject* buffer);  // +0x28
    uint64_t unk08;
    uint64_t unk10;
    int32_t type;    // +0x18
    int32_t index;   // +0x1c
};

struct BufferDefList {
    uint8_t unk00[0x28];
    BufferDef** defs;  // +0x28
    int32_t count;     // +0x30
};

struct SourceArray {
    void** items;
    int32_t size;
    int32_t capacityAndFlags;
    void* operator[](int i) const { return items[i]; }
};

struct ClothData {
    uint64_t unk00;
    uint64_t unk08;
    BufferDefList* setup;  // +0x10
    uint64_t unk18;
    SourceArray sources;   // +0x20
};

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

class BufferInstantiator {
public:
    virtual ~BufferInstantiator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual RefObject* FindBufferA(BufferDef* def);              // +0x20
    virtual RefObject* FindBufferB(BufferDef* def);              // +0x28
    virtual void SetBufferA(int i, RefObject* buffer);           // +0x30
    virtual void SetBufferB(int i, RefObject* buffer);           // +0x38
    virtual void Begin();                                        // +0x40
    virtual void End();                                          // +0x48
    virtual void Rejected(int i);                                // +0x50
    virtual void Missing(int i);                                 // +0x58

    uint64_t unk08;
    ClothData** data;   // +0x10
    int32_t* result;    // +0x18
};

RefObject* hclSimClothInstance_createCurrentPositionsPlug(void* src);
RefObject* hclSimClothInstance_createPreviousPositionsPlug(void* src);
void hclInstantiationUtil_addCurrentPositionsBuffer(BufferInstantiator* self, int i, RefObject* buffer);
void hclInstantiationUtil_addScratchBuffer(BufferInstantiator* self, int i, RefObject* buffer);
void hclInstantiationUtil_addShadowBuffer(BufferInstantiator* self, int i, RefObject* buffer);
RefObject* hclScratchBuffer_ctor(void* mem, BufferDef* def);
RefObject* hclShadowBuffer_ctor(void* mem, BufferDef* def);
RefObject* hclStaticShadowBuffer_ctor(void* mem, BufferDef* def);
void hkReferencedObject_removeReference(RefObject* obj);
void hkErrStream_ctor(void* stream, char* buf, int size);
void hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
int hkError_messageWarning(int id, const char* msg, const char* file, int line);
void hkErrStream_dtor(void* stream);

static inline void RemoveRef(RefObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->sizeAndCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->sizeAndCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThis();
    }
}

static inline void* AllocBlock(int size)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return tm->allocator->BlockAlloc(size);
}

void hclInstantiationUtil_instantiateBuffers(BufferInstantiator* self)
{
    self->Begin();
    ClothData* data = *self->data;
    BufferDefList* setup = data->setup;
    *self->result = 0;
    for (int i = 0; i < setup->count; ++i) {
        BufferDef* def = setup->defs[i];
        RefObject* buffer;
        switch (def->type) {
        case 1:
            buffer = hclSimClothInstance_createCurrentPositionsPlug(data->sources[def->index]);
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addCurrentPositionsBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 2:
            buffer = hclSimClothInstance_createPreviousPositionsPlug(data->sources[def->index]);
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addCurrentPositionsBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 4:
            buffer = self->FindBufferA(def);
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                self->SetBufferA(i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        case 5:
            buffer = self->FindBufferB(def);
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                self->SetBufferB(i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        case 6: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? hclScratchBuffer_ctor(mem, def) : 0;
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addScratchBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        }
        case 7: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? hclShadowBuffer_ctor(mem, def) : 0;
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                hclInstantiationUtil_addShadowBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        }
        case 8: {
            void* mem = AllocBlock(0x110);
            buffer = mem ? hclStaticShadowBuffer_ctor(mem, def) : 0;
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                hclInstantiationUtil_addShadowBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        }
        default: {
            char buf[0x200];
            uint64_t stream[3];
            hkErrStream_ctor(stream, buf, 0x200);
            hkOstream_operator_shl_hkOStream_2(stream, string_2305);
            hkError_messageWarning(0xabba38ad, buf, string_2292, 0x156);
            hkErrStream_dtor(stream);
            *self->result = 1;
            break;
        }
        }
    }
    self->End();
}
}   // namespace ns_hclInstantiationUtil_instantiateBuffers
