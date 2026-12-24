// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141e08000
namespace ns_hknpVehicleDriverInputAnalogStatus_operator_new_u_int64_void {
void* hknpVehicleDriverInputAnalogStatus_operator_new_u_int64_void(__int64, void* p)
{
    return p;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_operator_new_u_int64_void

// @f4 0x141e08010
namespace ns_hknpVehicleDefaultAnalogDriverInput_operator_delete {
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

void hknpVehicleDefaultAnalogDriverInput_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_operator_delete

// @f4 0x141e08060
namespace ns_hknpVehicleDriverInput_operator_delete {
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

void hknpVehicleDriverInput_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleDriverInput_operator_delete

// @f4 0x141e080b0
namespace ns_hknpVehicleDriverInputAnalogStatus_operator_delete {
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

void hknpVehicleDriverInputAnalogStatus_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_operator_delete

// @f4 0x141e08100
namespace ns_hknpVehicleDriverInputStatus_operator_delete {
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

void hknpVehicleDriverInputStatus_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleDriverInputStatus_operator_delete

// @f4 0x141e08150
namespace ns_hknpVehicleDefaultAnalogDriverInput_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_scalar_deleting_dtor

// @f4 0x141e081b0
namespace ns_hknpVehicleDriverInput_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleDriverInput_scalar_deleting_dtor

// @f4 0x141e08210
namespace ns_hknpVehicleDriverInputAnalogStatus_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_scalar_deleting_dtor

// @f4 0x141e08270
namespace ns_hknpVehicleDriverInputStatus_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleDriverInputStatus_scalar_deleting_dtor

// @f4 0x142b11f60
namespace ns_init_hknpVehicleDefaultAnalogDriverInputClass {
extern unsigned char hknpVehicleDefaultAnalogDriverInputClass_Members[];
extern unsigned char hknpVehicleDriverInputClass[];
extern unsigned char hknpVehicleDefaultAnalogDriverInputClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAnalogDriverInputClass()
{
    hkClass_ctor(hknpVehicleDefaultAnalogDriverInputClass, "hknpVehicleDefaultAnalogDriverInput", hknpVehicleDriverInputClass, 32, 0, 0, 0, 0, hknpVehicleDefaultAnalogDriverInputClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultAnalogDriverInputClass

// @f4 0x142b11fd0
namespace ns_init_hknpVehicleDefaultAnalogDriverInputTypeInfo {
extern const char* hknpVehicleDefaultAnalogDriverInputTypeInfo;
extern const char* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_scopedName;
extern void* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultAnalogDriverInputTypeInfo_m_size;
void* getVtablehknpVehicleDefaultAnalogDriverInput();
void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput(void* apObject);
void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput(void* apObject);

void init_hknpVehicleDefaultAnalogDriverInputTypeInfo()
{
	void* pType = getVtablehknpVehicleDefaultAnalogDriverInput();
	hknpVehicleDefaultAnalogDriverInputTypeInfo = "hknpVehicleDefaultAnalogDriverInput";
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_scopedName = "!hknpVehicleDefaultAnalogDriverInput";
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultAnalogDriverInput;
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput;
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_vtable = pType;
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpVehicleDefaultAnalogDriverInputTypeInfo

// @f4 0x142b12030
namespace ns_init_hknpVehicleDriverInputAnalogStatusClass {
extern unsigned char hknpVehicleDriverInputAnalogStatusClass_Members[];
extern unsigned char hknpVehicleDriverInputStatusClass[];
extern unsigned char hknpVehicleDriverInputAnalogStatusClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputAnalogStatusClass()
{
    hkClass_ctor(hknpVehicleDriverInputAnalogStatusClass, "hknpVehicleDriverInputAnalogStatus", hknpVehicleDriverInputStatusClass, 32, 0, 0, 0, 0, hknpVehicleDriverInputAnalogStatusClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDriverInputAnalogStatusClass

// @f4 0x142b120a0
namespace ns_init_hknpVehicleDriverInputAnalogStatusTypeInfo {
extern const char* hknpVehicleDriverInputAnalogStatusTypeInfo;
extern const char* hknpVehicleDriverInputAnalogStatusTypeInfo_m_scopedName;
extern void* hknpVehicleDriverInputAnalogStatusTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpVehicleDriverInputAnalogStatusTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpVehicleDriverInputAnalogStatusTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDriverInputAnalogStatusTypeInfo_m_size;
void* getVtablehknpVehicleDriverInputAnalogStatus();
void finishLoadedObjecthknpVehicleDriverInputAnalogStatus(void* apObject);
void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus(void* apObject);

void init_hknpVehicleDriverInputAnalogStatusTypeInfo()
{
	void* pType = getVtablehknpVehicleDriverInputAnalogStatus();
	hknpVehicleDriverInputAnalogStatusTypeInfo = "hknpVehicleDriverInputAnalogStatus";
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_scopedName = "!hknpVehicleDriverInputAnalogStatus";
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDriverInputAnalogStatus;
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus;
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_vtable = pType;
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpVehicleDriverInputAnalogStatusTypeInfo
