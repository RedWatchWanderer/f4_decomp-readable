// Functions of Havok/physics/physics/classes/reflections/hknpDisableCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05f00
namespace ns_finishLoadedObjecthknpDisableCollisionFilter {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpDisableCollisionFilter_vftable;

void finishLoadedObjecthknpDisableCollisionFilter(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpDisableCollisionFilter_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpDisableCollisionFilter

// @f4 0x141e05f20
namespace ns_cleanupLoadedObjecthknpDisableCollisionFilter {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDisableCollisionFilter(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDisableCollisionFilter

// @f4 0x141e05f30
namespace ns_getVtablehknpDisableCollisionFilter {
extern unsigned char hknpDisableCollisionFilter_vftable[];

void* getVtablehknpDisableCollisionFilter()
{
    return hknpDisableCollisionFilter_vftable;
}
}   // namespace ns_getVtablehknpDisableCollisionFilter

// @f4 0x141e05f40
namespace ns_hknpDisableCollisionFilter_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpDisableCollisionFilter_vftable[];

Object* hknpDisableCollisionFilter_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hknpDisableCollisionFilter_vftable;
    return apArg1;
}
}   // namespace ns_hknpDisableCollisionFilter_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e05f50
namespace ns_hknpDisableCollisionFilter_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpDisableCollisionFilter_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpDisableCollisionFilter_dtor

// @f4 0x141e05f60
namespace ns_hknpDisableCollisionFilter_operator_new {
// src: PC_PDB_2019 0x141e05f60
class hknpDisableCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpDisableCollisionFilter::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpDisableCollisionFilter_operator_new

// @f4 0x141e05f70
namespace ns_hknpDisableCollisionFilter_operator_delete {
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

void hknpDisableCollisionFilter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpDisableCollisionFilter_operator_delete

// @f4 0x141e05fc0
namespace ns_hknpDisableCollisionFilter_scalar_deleting_dtor {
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
}   // namespace ns_hknpDisableCollisionFilter_scalar_deleting_dtor

// @f4 0x142b106a0
namespace ns_init_hknpDisableCollisionFilterClass {
extern unsigned char hknpDisableCollisionFilterClass[];
extern unsigned char hknpCollisionFilterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpDisableCollisionFilterClass()
{
    hkClass_ctor(hknpDisableCollisionFilterClass, "hknpDisableCollisionFilter", hknpCollisionFilterClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDisableCollisionFilterClass

// @f4 0x142b10700
namespace ns_init_hknpDisableCollisionFilterTypeInfo {
extern const char* hknpDisableCollisionFilterTypeInfo;
extern const char* hknpDisableCollisionFilterTypeInfo_m_scopedName;
extern void* hknpDisableCollisionFilterTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDisableCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDisableCollisionFilterTypeInfo_m_vtable;
extern unsigned __int64 hknpDisableCollisionFilterTypeInfo_m_size;
void* getVtablehknpDisableCollisionFilter();
void finishLoadedObjecthknpDisableCollisionFilter(void* apObject);
void cleanupLoadedObjecthknpDisableCollisionFilter(void* apObject);

void init_hknpDisableCollisionFilterTypeInfo()
{
	void* pType = getVtablehknpDisableCollisionFilter();
	hknpDisableCollisionFilterTypeInfo = "hknpDisableCollisionFilter";
	hknpDisableCollisionFilterTypeInfo_m_scopedName = "!hknpDisableCollisionFilter";
	hknpDisableCollisionFilterTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDisableCollisionFilter;
	hknpDisableCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDisableCollisionFilter;
	hknpDisableCollisionFilterTypeInfo_m_vtable = pType;
	hknpDisableCollisionFilterTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hknpDisableCollisionFilterTypeInfo
