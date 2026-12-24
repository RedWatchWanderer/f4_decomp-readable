// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerGroupReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4820
namespace ns_hkbJigglerGroup_staticClass {
extern unsigned char hkbJigglerGroupClass[];

void* hkbJigglerGroup_staticClass()
{
    return hkbJigglerGroupClass;
}
}   // namespace ns_hkbJigglerGroup_staticClass

// @f4 0x141de4830
namespace ns_finishLoadedObjecthkbJigglerGroup {
extern uint8_t hkbJigglerGroup_vftable[];

void finishLoadedObjecthkbJigglerGroup(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(hkbJigglerGroup_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbJigglerGroup

// @f4 0x141de4860
namespace ns_cleanupLoadedObjecthkbJigglerGroup {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbJigglerGroup(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbJigglerGroup

// @f4 0x141de4870
namespace ns_getVtablehkbJigglerGroup {
extern unsigned char hkbJigglerGroup_vftable[];

void* getVtablehkbJigglerGroup()
{
    return hkbJigglerGroup_vftable;
}
}   // namespace ns_getVtablehkbJigglerGroup

// @f4 0x141de4880
namespace ns_hkRefPtr_hkbBoneIndexArray_ctor {
struct Obj
{
    void* hkRefPtr_hkbBoneIndexArray_ctor();
};

void* Obj::hkRefPtr_hkbBoneIndexArray_ctor()
{
    return this;
}
}   // namespace ns_hkRefPtr_hkbBoneIndexArray_ctor

// @f4 0x141de4890
namespace ns_hkbJigglerGroup_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char hkbJigglerGroup_vftable[];

Object* hkbJigglerGroup_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = hkbJigglerGroup_vftable;
    return apArg1;
}
}   // namespace ns_hkbJigglerGroup_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de48b0
namespace ns_hkRefPtr_hkbBoneIndexArray_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBoneIndexArray_dtor

// @f4 0x141de4920
namespace ns_hkbJigglerGroup_operator_delete {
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

void hkbJigglerGroup_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbJigglerGroup_operator_delete

// @f4 0x141de4970
namespace ns_hkbJigglerGroup_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbJigglerGroup_dtor(void* self);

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
    hkbJigglerGroup_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbJigglerGroup_scalar_deleting_dtor

// @f4 0x142afd170
namespace ns_init_hkbJigglerGroupClass {
extern unsigned char hkbJigglerGroupClass_Members[];
extern unsigned char hkbJigglerGroup_Default[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbJigglerGroupClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerGroupClass()
{
    hkClass_ctor(hkbJigglerGroupClass, "hkbJigglerGroup", hkbBindableClass, 88, 0, 0, 0, 0, hkbJigglerGroupClass_Members, 10, hkbJigglerGroup_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbJigglerGroupClass

// @f4 0x142afd1e0
namespace ns_init_hkbJigglerGroupTypeInfo {
extern const void* hkbJigglerGroupTypeInfo;
extern const void* hkbJigglerGroupTypeInfo_m_scopedName;
extern void (*hkbJigglerGroupTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbJigglerGroupTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbJigglerGroupTypeInfo_m_vtable;
extern unsigned __int64 hkbJigglerGroupTypeInfo_m_size;
extern char str_hkbJigglerGroup[];
extern char str_hkbJigglerGroup_2[];
void* getVtablehkbJigglerGroup();
void finishLoadedObjecthkbJigglerGroup();
void cleanupLoadedObjecthkbJigglerGroup();

void init_hkbJigglerGroupTypeInfo()
{
	void* pResult = getVtablehkbJigglerGroup();
	hkbJigglerGroupTypeInfo = str_hkbJigglerGroup;
	hkbJigglerGroupTypeInfo_m_scopedName = str_hkbJigglerGroup_2;
	hkbJigglerGroupTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbJigglerGroup;
	hkbJigglerGroupTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbJigglerGroup;
	hkbJigglerGroupTypeInfo_m_vtable = pResult;
	hkbJigglerGroupTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkbJigglerGroupTypeInfo
