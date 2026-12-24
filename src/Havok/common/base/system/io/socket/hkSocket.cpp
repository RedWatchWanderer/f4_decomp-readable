// Functions of Havok/common/base/system/io/socket/hkSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419976d0
namespace ns_hkSocket_getAddress {
typedef void (*Callback1V)(uint64_t);
extern uint64_t hkSocket_s_platformGetAddressString;

void hkSocket_getAddress(uint64_t argument1,uint64_t argument2,uint32_t *argument3)
{
  ((Callback1V)(hkSocket_s_platformGetAddressString))((uint64_t)(argument2));
  *argument3 = 0xffffffff;
  return;
}
}   // namespace ns_hkSocket_getAddress

// @f4 0x141997780
namespace ns_hkSocket_ReaderAdapter_read {
struct Sink {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual int unk30(void* buffer, int count);
};

struct Stream {
    uint64_t unk00;
    uint64_t unk08;
    Sink* sink;
};

int hkSocket_ReaderAdapter_read(Stream* stream, void* buffer, int count)
{
    int written = 0;
    if (count > 0) {
        do {
            int result = stream->sink->unk30((char*)buffer + written, count - written);
            written += result;
            if (result == 0)
                return written;
        } while (written < count);
    }
    return count;
}
}   // namespace ns_hkSocket_ReaderAdapter_read

// @f4 0x141997800
namespace ns_hkSocket_ReaderAdapter_isOk {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkSocket_ReaderAdapter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace ns_hkSocket_ReaderAdapter_isOk

// @f4 0x141997830
namespace ns_hkSocket_WriterAdapter_write {
struct Reader {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual int read(void* buffer, int count);
};

struct Stream {
    uint64_t unk00;
    uint64_t unk08;
    Reader* reader;
};

int hkSocket_WriterAdapter_write(Stream* stream, char* buffer, int count)
{
    int total = 0;
    if (count > 0) {
        do {
            int read = stream->reader->read(buffer + total, count - total);
            total += read;
            if (read == 0)
                return total;
        } while (total < count);
    }
    return count;
}
}   // namespace ns_hkSocket_WriterAdapter_write

// @f4 0x1419978b0
namespace ns_hkSocket_WriterAdapter_isOk {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkSocket_WriterAdapter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace ns_hkSocket_WriterAdapter_isOk

// @f4 0x1419978e0
namespace ns_hkSocketCreate {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkBsdSocket_ctor(uint64_t, uint64_t);

void hkSocketCreate(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 == 0) {
    return;
  }
  hkBsdSocket_ctor((uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
  return;
}
}   // namespace ns_hkSocketCreate

// @f4 0x1419979a0
namespace ns_hkBsdSocket_operator_new {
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

void hkBsdSocket_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkBsdSocket_operator_new

// @f4 0x1419979d0
namespace ns_hkSocket_ReaderAdapter_operator_delete {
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

void hkSocket_ReaderAdapter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkSocket_ReaderAdapter_operator_delete

// @f4 0x141997a20
namespace ns_hkSocket_WriterAdapter_operator_delete {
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

void hkSocket_WriterAdapter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkSocket_WriterAdapter_operator_delete

// @f4 0x141997a70
namespace ns_hkSocket_operator_delete {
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

void hkSocket_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkSocket_operator_delete

// @f4 0x141997ac0
namespace ns_hkSocket_ReaderAdapter_scalar_deleting_dtor {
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
}   // namespace ns_hkSocket_ReaderAdapter_scalar_deleting_dtor

// @f4 0x141997b20
namespace ns_hkSocket_WriterAdapter_scalar_deleting_dtor {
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
}   // namespace ns_hkSocket_WriterAdapter_scalar_deleting_dtor

// @f4 0x141997b80
namespace ns_hkSocket_scalar_deleting_dtor {
extern void* hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct Object2
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData
{
    char pad00[0x58];
    Object2* allocator58;
};

struct Object
{
    void* vtable00;
    char pad08[0x2];
    uint16_t size0a;
    char pad0c[0x4];
    void* vtable10;
    char pad18[0x10];
    void* vtable28;
};

Object* hkSocket_scalar_deleting_dtor(Object* object, uint8_t flags)
{
    void* vtable = &hkBaseObject_vftable;
    object->vtable28 = vtable;
    object->vtable10 = vtable;
    object->vtable00 = vtable;

    if (flags & 1)
    {
        uint32_t size = 0x40;
        if (object->size0a != 0xffff)
            size = object->size0a;

        ThreadData* threadData = (ThreadData*)((void* (*)(DWORD))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        Object2* allocator = threadData->allocator58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace ns_hkSocket_scalar_deleting_dtor

// @f4 0x141997bf0
namespace ns_hkSocket_asyncSelect {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkSocket_asyncSelect(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkSocket_asyncSelect

// @f4 0x141997c00
namespace ns_hkSocket_canRead {
// src: PC_PDB_2019 (hkSocket), 64 bytes
class hkSocket {
public:
    virtual bool canRead();
};

// The base socket cannot be read from.
// src: PC_PDB_2019 0x141997c00
bool hkSocket::canRead()
{
    return false;
}
}   // namespace ns_hkSocket_canRead
