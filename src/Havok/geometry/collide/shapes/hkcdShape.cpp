// Functions of Havok/geometry/collide/shapes/hkcdShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x141f34790
namespace ns_hkcdShape_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdShape_vftable[];

Object* hkcdShape_ctor(Object* apArg1)
{
    apArg1->m0 = hkcdShape_vftable;
    return apArg1;
}
}   // namespace ns_hkcdShape_ctor

// @f4 0x141f347a0
namespace ns_hkEnum_hkcdShapeDispatchType_ShapeDispatchTypeEnum_unsigned_char_ctor {
struct Obj
{
    void* hkEnum_hkcdShapeDispatchType_ShapeDispatchTypeEnum_unsigned_char_ctor();
};

void* Obj::hkEnum_hkcdShapeDispatchType_ShapeDispatchTypeEnum_unsigned_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hkcdShapeDispatchType_ShapeDispatchTypeEnum_unsigned_char_ctor

// @f4 0x141f347b0
namespace ns_hkEnum_hkcdShapeInfoCodecType_ShapeInfoCodecTypeEnum_unsigned_char_ctor {
struct Obj
{
    void* hkEnum_hkcdShapeInfoCodecType_ShapeInfoCodecTypeEnum_unsigned_char_ctor();
};

void* Obj::hkEnum_hkcdShapeInfoCodecType_ShapeInfoCodecTypeEnum_unsigned_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hkcdShapeInfoCodecType_ShapeInfoCodecTypeEnum_unsigned_char_ctor

// @f4 0x141f347c0
namespace ns_hkEnum_hkcdShapeType_ShapeTypeEnum_unsigned_char_ctor {
struct Obj
{
    void* hkEnum_hkcdShapeType_ShapeTypeEnum_unsigned_char_ctor();
};

void* Obj::hkEnum_hkcdShapeType_ShapeTypeEnum_unsigned_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hkcdShapeType_ShapeTypeEnum_unsigned_char_ctor

// @f4 0x141f347d0
namespace ns_hkcdShape_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkcdShape_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdShape_dtor

// @f4 0x141f347e0
namespace ns_hkcdShape_operator_delete {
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

void hkcdShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkcdShape_operator_delete

// @f4 0x141f34830
namespace ns_hkcdShape_scalar_deleting_dtor {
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
}   // namespace ns_hkcdShape_scalar_deleting_dtor
