// Functions of Havok/common/serialize/classes/reflections/hkResourceHandleReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9000
namespace ns_finishLoadedObjecthkMemoryResourceContainer {
// The finishing flag passed to Havok's finishLoadedObject hooks.
typedef int hkFinishLoadedObjectFlag;

// Constructor of the memory-resource container, rebuilt in place by the hook.
void hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(void* p, hkFinishLoadedObjectFlag finishing);

// src: PC_PDB_2019 0x141de9000
void finishLoadedObjecthkMemoryResourceContainer(void* p, hkFinishLoadedObjectFlag finishing)
{
    if (!p)
        return;
    hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(p, finishing);
}
}   // namespace ns_finishLoadedObjecthkMemoryResourceContainer

// @f4 0x141de9020
namespace ns_cleanupLoadedObjecthkMemoryResourceContainer {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryResourceContainer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryResourceContainer

// @f4 0x141de9030
namespace ns_getVtablehkMemoryResourceContainer {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkMemoryResourceContainer()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkMemoryResourceContainer

// @f4 0x141de9050
namespace ns_finishLoadedObjecthkMemoryResourceHandleExternalLink {
// src: PC_PDB_2019 0x141de9050

// The finish-loaded constructor of hkStringPtr. It receives the address to initialise and
// the finishing flag; an empty string pointer needs no other state.
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, int finishing);

struct Link {
    void* a;
    void* b;
};

// The reflection finisher for hkMemoryResourceHandleExternalLink: both string pointers in
// the object are finish-constructed, with the null object skipped.
void finishLoadedObjecthkMemoryResourceHandleExternalLink(Link* p, int finishing)
{
    if (!p) return;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(p, finishing);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->b, finishing);
}
}   // namespace ns_finishLoadedObjecthkMemoryResourceHandleExternalLink

// @f4 0x141de9090
namespace ns_cleanupLoadedObjecthkMemoryResourceHandleExternalLink {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkMemoryResourceHandleExternalLink(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryResourceHandleExternalLink

// @f4 0x141de90c0
namespace ns_finishLoadedObjecthkMemoryResourceHandle {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkMemoryResourceHandle(void* apThis)
{
	if (apThis)
		hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkMemoryResourceHandle

// @f4 0x141de90e0
namespace ns_cleanupLoadedObjecthkMemoryResourceHandle {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryResourceHandle(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryResourceHandle

// @f4 0x141de90f0
namespace ns_getVtablehkMemoryResourceHandle {
// addr: 0x141de90f0
// src: reasoned from disassembly of hkMemoryResourceHandle construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkMemoryResourceHandle_141de90f0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(hkMemoryResourceHandle_141de90f0* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkMemoryResourceHandle()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkMemoryResourceHandle_141de90f0 obj;
    hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkMemoryResourceHandle

// @f4 0x141de9140
namespace ns_hkMemoryResourceHandle_ExternalLink_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkMemoryResourceHandle_ExternalLink_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_dtor

// @f4 0x141de9190
namespace ns_hkMemoryResourceHandle_ExternalLink_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMemoryResourceHandle_ExternalLink_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_operator_delete

// @f4 0x141de91d0
namespace ns_hkMemoryResourceHandle_ExternalLink_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorDispatch
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* hkMemoryResourceHandle_ExternalLink_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* context = (ThreadContext*)tls;
        AllocatorDispatch* dispatch = (AllocatorDispatch*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_scalar_deleting_dtor
