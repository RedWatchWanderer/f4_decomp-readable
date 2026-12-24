// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9150
namespace ns_finishLoadedObjecthkxSparselyAnimatedString {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxSparselyAnimatedString_vftable;

void finishLoadedObjecthkxSparselyAnimatedString(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxSparselyAnimatedString_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxSparselyAnimatedString

// @f4 0x141ab9170
namespace ns_cleanupLoadedObjecthkxSparselyAnimatedString {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedString(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxSparselyAnimatedString

// @f4 0x141ab9180
namespace ns_getVtablehkxSparselyAnimatedString {
extern unsigned char hkxSparselyAnimatedString_vftable[];

void* getVtablehkxSparselyAnimatedString()
{
    return hkxSparselyAnimatedString_vftable;
}
}   // namespace ns_getVtablehkxSparselyAnimatedString

// @f4 0x141ab9190
namespace ns_hkxSparselyAnimatedString_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkxSparselyAnimatedString_vftable[];

Object* hkxSparselyAnimatedString_ctor(Object* apArg1)
{
    apArg1->m0 = hkxSparselyAnimatedString_vftable;
    return apArg1;
}
}   // namespace ns_hkxSparselyAnimatedString_ctor

// @f4 0x141ab9280
namespace ns_hkxSparselyAnimatedString_operator_delete {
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

void hkxSparselyAnimatedString_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkxSparselyAnimatedString_operator_delete

// @f4 0x141ab92d0
namespace ns_hkxSparselyAnimatedString_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxSparselyAnimatedString_dtor(void* self);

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
    hkxSparselyAnimatedString_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkxSparselyAnimatedString_scalar_deleting_dtor

// @f4 0x142aeaa20
namespace ns_init_hkxSparselyAnimatedStringClass {
extern unsigned char hkxSparselyAnimatedStringClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxSparselyAnimatedStringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedStringClass()
{
    hkClass_ctor(hkxSparselyAnimatedStringClass, "hkxSparselyAnimatedString", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkxSparselyAnimatedStringClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxSparselyAnimatedStringClass

// @f4 0x142aeaa90
namespace ns_init_hkxSparselyAnimatedStringTypeInfo {
extern const char* hkxSparselyAnimatedStringTypeInfo;
extern const char* hkxSparselyAnimatedStringTypeInfo_m_scopedName;
extern void* hkxSparselyAnimatedStringTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxSparselyAnimatedStringTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxSparselyAnimatedStringTypeInfo_m_vtable;
extern unsigned __int64 hkxSparselyAnimatedStringTypeInfo_m_size;
void* getVtablehkxSparselyAnimatedString();
void finishLoadedObjecthkxSparselyAnimatedString(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedString(void* apObject);

void init_hkxSparselyAnimatedStringTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedString();
	hkxSparselyAnimatedStringTypeInfo = "hkxSparselyAnimatedString";
	hkxSparselyAnimatedStringTypeInfo_m_scopedName = "!hkxSparselyAnimatedString";
	hkxSparselyAnimatedStringTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxSparselyAnimatedString;
	hkxSparselyAnimatedStringTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxSparselyAnimatedString;
	hkxSparselyAnimatedStringTypeInfo_m_vtable = pType;
	hkxSparselyAnimatedStringTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkxSparselyAnimatedStringTypeInfo
