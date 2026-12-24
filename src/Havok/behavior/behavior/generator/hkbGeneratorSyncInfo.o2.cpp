// Functions of Havok/behavior/behavior/generator/hkbGeneratorSyncInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc550
namespace ns_hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbReferencedGeneratorSyncInfo_vftable[];

Object* hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbReferencedGeneratorSyncInfo_vftable;
    return apArg1;
}
}   // namespace ns_hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418bc560
namespace ns_hkbGeneratorSyncInfo_ActiveInterval_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1418bc560  hkbGeneratorSyncInfo::SyncPoint::SyncPoint()
struct hkbGeneratorSyncInfo_ActiveInterval_ctor_hkFinishLoadedObjectFlag
{
    hkbGeneratorSyncInfo_ActiveInterval_ctor_hkFinishLoadedObjectFlag();
};

hkbGeneratorSyncInfo_ActiveInterval_ctor_hkFinishLoadedObjectFlag::hkbGeneratorSyncInfo_ActiveInterval_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkbGeneratorSyncInfo_ActiveInterval_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418bc570
namespace ns_hkbGeneratorSyncInfo_SyncPoint_ctor {
// src: PC_PDB_2019 0x1418bc570  hkbGeneratorSyncInfo::SyncPoint::SyncPoint()
struct hkbGeneratorSyncInfo_SyncPoint_ctor
{
    hkbGeneratorSyncInfo_SyncPoint_ctor();
};

hkbGeneratorSyncInfo_SyncPoint_ctor::hkbGeneratorSyncInfo_SyncPoint_ctor()
{
}
}   // namespace ns_hkbGeneratorSyncInfo_SyncPoint_ctor

// @f4 0x1418bc580
namespace ns_hkbGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
    uint8_t pad8f[0x1];
    unsigned char m90; // +0x90
};

void hkString_memCpy(void*, void*, int);
void hkbGeneratorSyncInfo_ActiveInterval_ctor_void(void*, void*);

void* hkbGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo(Object* apArg1, void* apArg2)
{
    hkbGeneratorSyncInfo_ActiveInterval_ctor_void(&apArg1->m90, apArg2);
    hkString_memCpy(apArg1, apArg2, 0xa8);
    apArg1->m8e = 0;
    return apArg1;
}
}   // namespace ns_hkbGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo

// @f4 0x1418bc5e0
namespace ns_hkbReferencedGeneratorSyncInfo_operator_delete {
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

void hkbReferencedGeneratorSyncInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbReferencedGeneratorSyncInfo_operator_delete

// @f4 0x1418bc630
namespace ns_hkbReferencedGeneratorSyncInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbReferencedGeneratorSyncInfo_scalar_deleting_dtor
