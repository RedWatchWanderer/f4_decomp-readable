// Functions of Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5d90
namespace ns_finishLoadedObjecthkbMirroredSkeletonInfo {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbMirroredSkeletonInfo_vftable;

void finishLoadedObjecthkbMirroredSkeletonInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbMirroredSkeletonInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbMirroredSkeletonInfo

// @f4 0x1419b5db0
namespace ns_cleanupLoadedObjecthkbMirroredSkeletonInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMirroredSkeletonInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMirroredSkeletonInfo

// @f4 0x1419b5dc0
namespace ns_getVtablehkbMirroredSkeletonInfo {
extern unsigned char hkbMirroredSkeletonInfo_vftable[];

void* getVtablehkbMirroredSkeletonInfo()
{
    return hkbMirroredSkeletonInfo_vftable;
}
}   // namespace ns_getVtablehkbMirroredSkeletonInfo

// @f4 0x1419b5dd0
namespace ns_hkbMirroredSkeletonInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbMirroredSkeletonInfo_vftable[];

Object* hkbMirroredSkeletonInfo_ctor(Object* apArg1)
{
    apArg1->m0 = hkbMirroredSkeletonInfo_vftable;
    return apArg1;
}
}   // namespace ns_hkbMirroredSkeletonInfo_ctor

// @f4 0x1419b5de0
namespace ns_hkbMirroredSkeletonInfo_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbMirroredSkeletonInfo_dtor(Object* apArg1)
{
    int value = apArg1->m3c;
    apArg1->m38 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    int value2 = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbMirroredSkeletonInfo_dtor

// @f4 0x1419b5e80
namespace ns_hkbMirroredSkeletonInfo_operator_delete {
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

void hkbMirroredSkeletonInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbMirroredSkeletonInfo_operator_delete

// @f4 0x1419b5ed0
namespace ns_hkbMirroredSkeletonInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbMirroredSkeletonInfo_dtor(void* self);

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
    hkbMirroredSkeletonInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbMirroredSkeletonInfo_scalar_deleting_dtor

// @f4 0x142ae5770
namespace ns_init_hkbMirroredSkeletonInfoClass {
// Havok type-info registration for hkbMirroredSkeletonInfo.  src: reasoned name (the
// binary has hkxSparselyAnimatedBool_Register; this fills the same kind of info record).
extern void* hkbMirroredSkeletonInfoClass;
extern void* hkReferencedObjectClass_2;
extern void* hkbMirroredSkeletonInfoClass_Members;
extern void* hkbMirroredSkeletonInfo_Default;

extern void* hkClass_ctor(void* info, const char* name, void* vtable, uint32_t size,
                           uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                           void* a9, uint32_t a10, void* a11, uint64_t a12,
                           uint32_t a13, uint32_t a14);

void hkbMirroredSkeletonInfo_Register()
{
    hkClass_ctor(&hkbMirroredSkeletonInfoClass, "hkbMirroredSkeletonInfo", &hkReferencedObjectClass_2, 0x40,
                  0, 0, 0, 0, &hkbMirroredSkeletonInfoClass_Members, 3, &hkbMirroredSkeletonInfo_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbMirroredSkeletonInfoClass

// @f4 0x142ae57e0
namespace ns_init_hkbMirroredSkeletonInfoTypeInfo {
extern const char* hkbMirroredSkeletonInfoTypeInfo;
extern const char* hkbMirroredSkeletonInfoTypeInfo_m_scopedName;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbMirroredSkeletonInfoTypeInfo_m_size;
void* getVtablehkbMirroredSkeletonInfo();
void finishLoadedObjecthkbMirroredSkeletonInfo(void* apObject);
void cleanupLoadedObjecthkbMirroredSkeletonInfo(void* apObject);

void init_hkbMirroredSkeletonInfoTypeInfo()
{
	void* pType = getVtablehkbMirroredSkeletonInfo();
	hkbMirroredSkeletonInfoTypeInfo = "hkbMirroredSkeletonInfo";
	hkbMirroredSkeletonInfoTypeInfo_m_scopedName = "!hkbMirroredSkeletonInfo";
	hkbMirroredSkeletonInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbMirroredSkeletonInfo;
	hkbMirroredSkeletonInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbMirroredSkeletonInfo;
	hkbMirroredSkeletonInfoTypeInfo_m_vtable = pType;
	hkbMirroredSkeletonInfoTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbMirroredSkeletonInfoTypeInfo
