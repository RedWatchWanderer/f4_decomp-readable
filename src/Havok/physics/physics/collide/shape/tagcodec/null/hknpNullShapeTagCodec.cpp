// Functions of Havok/physics/physics/collide/shape/tagcodec/null/hknpNullShapeTagCodec in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14176a6d0
namespace ns_hknpNullShapeTagCodec_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hknpNullShapeTagCodec_vftable[];

Object* hknpNullShapeTagCodec_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hknpNullShapeTagCodec_vftable;
    return apArg1;
}
}   // namespace ns_hknpNullShapeTagCodec_ctor

// @f4 0x14176a6f0
namespace ns_hknpNullShapeTagCodec_decode {
class hkBaseObject {
public:
    virtual void hknpNullShapeTagCodec_decode();
};

// src: PC_PDB_2019 0x14176a6f0
void hkBaseObject::hknpNullShapeTagCodec_decode() {}
}   // namespace ns_hknpNullShapeTagCodec_decode

// @f4 0x14176a700
namespace ns_hkEnum_hknpShapeTagCodec_Type_unsigned_char_ctor {
struct Obj { unsigned char f; Obj(int e); };
Obj::Obj(int e) { f = (unsigned char)e; }
}   // namespace ns_hkEnum_hknpShapeTagCodec_Type_unsigned_char_ctor

// @f4 0x14176a710
namespace ns_hknpShapeTagCodec_ctor {
// src: PC_PDB_2019 0x14176a710 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char
{
    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hknpShapeTagCodec(hknpShapeTagCodec::Type);

    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char m_type;   // 10 hkEnum<enum hknpShapeTagCodec::Type,unsigned char>
};

hknpShapeTagCodec::hknpShapeTagCodec(hknpShapeTagCodec::Type type)
    : m_type((uint8_t)type)
{
}
}   // namespace ns_hknpShapeTagCodec_ctor

// @f4 0x14176a730
namespace ns_hknpNullShapeTagCodec_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpNullShapeTagCodec_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpNullShapeTagCodec_dtor

// @f4 0x14176a740
namespace ns_hknpShapeTagCodec_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpShapeTagCodec_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpShapeTagCodec_dtor

// @f4 0x14176a750
namespace ns_hknpNullShapeTagCodec_operator_delete {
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

void hknpNullShapeTagCodec_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpNullShapeTagCodec_operator_delete

// @f4 0x14176a7a0
namespace ns_hknpShapeTagCodec_operator_delete {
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

void hknpShapeTagCodec_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpShapeTagCodec_operator_delete

// @f4 0x14176a7f0
namespace ns_hknpNullShapeTagCodec_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpNullShapeTagCodec_scalar_deleting_dtor

// @f4 0x14176a850
namespace ns_hknpShapeTagCodec_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpShapeTagCodec_scalar_deleting_dtor
