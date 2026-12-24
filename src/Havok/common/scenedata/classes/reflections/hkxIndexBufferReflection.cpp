// Functions of Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97740
namespace ns_hkxIndexBuffer_staticClass {
extern unsigned char hkxIndexBufferClass[];

void* hkxIndexBuffer_staticClass()
{
    return hkxIndexBufferClass;
}
}   // namespace ns_hkxIndexBuffer_staticClass

// @f4 0x141a97750
namespace ns_finishLoadedObjecthkxIndexBuffer {
extern uint8_t hkxIndexBuffer_vftable;

void finishLoadedObjecthkxIndexBuffer(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxIndexBuffer_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxIndexBuffer

// @f4 0x141a97770
namespace ns_cleanupLoadedObjecthkxIndexBuffer {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxIndexBuffer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxIndexBuffer

// @f4 0x141a97780
namespace ns_getVtablehkxIndexBuffer {
extern unsigned char hkxIndexBuffer_vftable[];

void* getVtablehkxIndexBuffer()
{
    return hkxIndexBuffer_vftable;
}
}   // namespace ns_getVtablehkxIndexBuffer

// @f4 0x141a97790
namespace ns_hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor {
// src: PC_PDB_2019 0x141a97790  hkEnum<hkxIndexBuffer::IndexType,signed char>::hkEnum<hkxIndexBuffer::IndexType,signed char>()
struct hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor
{
    hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor();
};

hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor::hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor

// @f4 0x141a977a0
namespace ns_hkxIndexBuffer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkxIndexBuffer_vftable[];

Object* hkxIndexBuffer_ctor(Object* apArg1)
{
    apArg1->m0 = hkxIndexBuffer_vftable;
    return apArg1;
}
}   // namespace ns_hkxIndexBuffer_ctor

// @f4 0x141a97860
namespace ns_hkxIndexBuffer_operator_delete {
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

void hkxIndexBuffer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkxIndexBuffer_operator_delete

// @f4 0x141a978b0
namespace ns_hkxIndexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxIndexBuffer_dtor(void* self);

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
    hkxIndexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkxIndexBuffer_scalar_deleting_dtor

// @f4 0x142ae9b00
namespace ns_init_hkxIndexBufferClass {
extern unsigned char hkxIndexBufferEnums[];
extern unsigned char hkxIndexBufferClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxIndexBufferClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxIndexBufferClass()
{
    hkClass_ctor(hkxIndexBufferClass, "hkxIndexBuffer", hkReferencedObjectClass_2, 64, 0, 0, hkxIndexBufferEnums, 1, hkxIndexBufferClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxIndexBufferClass

// @f4 0x142ae9b70
namespace ns_init_hkxIndexBufferClass_Members {
extern uint64_t hkxIndexBufferIndexTypeEnum;
extern uint64_t hkxIndexBufferClass_Members_0_m_enum;

void init_hkxIndexBufferClass_Members()
{
    hkxIndexBufferClass_Members_0_m_enum = hkxIndexBufferIndexTypeEnum;
}
}   // namespace ns_init_hkxIndexBufferClass_Members

// @f4 0x142ae9b80
namespace ns_init_hkxIndexBufferTypeInfo {
extern const char* hkxIndexBufferTypeInfo;
extern const char* hkxIndexBufferTypeInfo_m_scopedName;
extern void* hkxIndexBufferTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxIndexBufferTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxIndexBufferTypeInfo_m_vtable;
extern unsigned __int64 hkxIndexBufferTypeInfo_m_size;
void* getVtablehkxIndexBuffer();
void finishLoadedObjecthkxIndexBuffer(void* apObject);
void cleanupLoadedObjecthkxIndexBuffer(void* apObject);

void init_hkxIndexBufferTypeInfo()
{
	void* pType = getVtablehkxIndexBuffer();
	hkxIndexBufferTypeInfo = "hkxIndexBuffer";
	hkxIndexBufferTypeInfo_m_scopedName = "!hkxIndexBuffer";
	hkxIndexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxIndexBuffer;
	hkxIndexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxIndexBuffer;
	hkxIndexBufferTypeInfo_m_vtable = pType;
	hkxIndexBufferTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkxIndexBufferTypeInfo
