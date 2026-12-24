// Functions of Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141769dc0
namespace ns_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpBroadPhaseConfig_vftable[];

Object* hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hknpBroadPhaseConfig_vftable;
    return apArg1;
}
}   // namespace ns_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag

// @f4 0x141769de0
namespace ns_hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig {
extern "C" {
extern uint8_t hknpDefaultBroadPhaseConfig_vftable[];
}

struct hknpBroadPhaseConfig
{
    struct Layer
    {
        uint32_t volatile m_collisionFilterInfo;
        uint8_t volatile m_enabled;
    };

    void* volatile vftable;
    uint32_t volatile m_memSizeAndFlags;
};

struct hknpDefaultBroadPhaseConfig : hknpBroadPhaseConfig
{
    Layer m_layers[4];

    hknpDefaultBroadPhaseConfig* hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig();
};

hknpDefaultBroadPhaseConfig* hknpDefaultBroadPhaseConfig::hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig()
{
    m_memSizeAndFlags = 0xffff0001u;
    vftable = (void*)hknpDefaultBroadPhaseConfig_vftable;
    m_layers[3].m_collisionFilterInfo = 1u;
    m_layers[3].m_enabled = (uint8_t)0;
    m_layers[0].m_collisionFilterInfo = 1u;
    m_layers[0].m_enabled = (uint8_t)1;
    m_layers[2].m_collisionFilterInfo = 1u;
    m_layers[2].m_enabled = (uint8_t)0;
    m_layers[1].m_collisionFilterInfo = 0u;
    hknpDefaultBroadPhaseConfig* result = this;
    m_layers[1].m_enabled = (uint8_t)1;
    return result;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig

// @f4 0x141769e30
namespace ns_hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object);

extern const char hknpDefaultBroadPhaseConfig_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(object);
    object->vtable = &hknpDefaultBroadPhaseConfig_vftable;
    return object;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag

// @f4 0x141769e60
namespace ns_hknpDefaultBroadPhaseConfig_getNumLayers {
// Fixed result: always reports four.
int hknpDefaultBroadPhaseConfig_getNumLayers()
{
    return 4;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_getNumLayers

// @f4 0x141769e70
namespace ns_hknpDefaultBroadPhaseConfig_getLayer {
uint64_t* hknpDefaultBroadPhaseConfig_getLayer(uint64_t* base, uint8_t index)
{
    return base + (uint64_t)index + 2;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_getLayer

// @f4 0x141769e90
namespace ns_hknpDefaultBroadPhaseConfig_getLayerIndices {
struct TableEntry
{
    uint8_t unk00[0x40];
    uint32_t flags;
    uint8_t unk44[0x4c];
};

void hknpDefaultBroadPhaseConfig_getLayerIndices(void* context, const uint32_t* indices, int32_t count, const TableEntry* table, uint8_t* output)
{
    for (int64_t i = 0; i < count; ++i)
    {
        uint32_t index = *indices;
        uint32_t flags = table[index].flags;
        if (flags & 0x100)
            *output = 1;
        else if (flags & 8)
            *output = 0;
        else
            *output = static_cast<uint8_t>((flags & 1) | 2);
        ++indices;
        ++output;
    }
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_getLayerIndices

// @f4 0x141769ee0
namespace ns_hknpBroadPhaseConfig_Layer_ctor {
// src: PC_PDB_2019 0x141769ee0  hknpBroadPhaseConfig::Layer::Layer()
struct hknpBroadPhaseConfig_Layer_ctor
{
    hknpBroadPhaseConfig_Layer_ctor();
};

hknpBroadPhaseConfig_Layer_ctor::hknpBroadPhaseConfig_Layer_ctor()
{
}
}   // namespace ns_hknpBroadPhaseConfig_Layer_ctor

// @f4 0x141769ef0
namespace ns_hknpBroadPhaseConfig_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hknpBroadPhaseConfig_vftable[];

Object* hknpBroadPhaseConfig_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hknpBroadPhaseConfig_vftable;
    return apArg1;
}
}   // namespace ns_hknpBroadPhaseConfig_ctor

// @f4 0x141769f10
namespace ns_hknpBroadPhaseConfig_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpBroadPhaseConfig_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpBroadPhaseConfig_dtor

// @f4 0x141769f20
namespace ns_hknpDefaultBroadPhaseConfig_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpDefaultBroadPhaseConfig_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_dtor

// @f4 0x141769f30
namespace ns_hknpBroadPhaseConfig_operator_delete {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141769f30
void hknpBroadPhaseConfig::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	router->heap->blockFree(p, numBytes);
}
}   // namespace ns_hknpBroadPhaseConfig_operator_delete

// @f4 0x141769f80
namespace ns_hknpDefaultBroadPhaseConfig_operator_delete {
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

void hknpDefaultBroadPhaseConfig_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_operator_delete

// @f4 0x141769fd0
namespace ns_hknpBroadPhaseConfig_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBroadPhaseConfig_scalar_deleting_dtor

// @f4 0x14176a030
namespace ns_hknpDefaultBroadPhaseConfig_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_scalar_deleting_dtor
