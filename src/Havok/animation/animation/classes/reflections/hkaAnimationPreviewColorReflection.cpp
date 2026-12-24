// Functions of Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12710
namespace ns_finishLoadedObjecthkaAnimationPreviewColorContainer {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaAnimationPreviewColorContainer_vftable;

void finishLoadedObjecthkaAnimationPreviewColorContainer(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaAnimationPreviewColorContainer_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaAnimationPreviewColorContainer

// @f4 0x141e12730
namespace ns_cleanupLoadedObjecthkaAnimationPreviewColorContainer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationPreviewColorContainer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaAnimationPreviewColorContainer

// @f4 0x141e12740
namespace ns_getVtablehkaAnimationPreviewColorContainer {
extern unsigned char hkaAnimationPreviewColorContainer_vftable[];

void* getVtablehkaAnimationPreviewColorContainer()
{
    return hkaAnimationPreviewColorContainer_vftable;
}
}   // namespace ns_getVtablehkaAnimationPreviewColorContainer

// @f4 0x141e12750
namespace ns_hkaAnimationPreviewColorContainer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaAnimationPreviewColorContainer_vftable[];

Object* hkaAnimationPreviewColorContainer_ctor(Object* apArg1)
{
    apArg1->m0 = hkaAnimationPreviewColorContainer_vftable;
    return apArg1;
}
}   // namespace ns_hkaAnimationPreviewColorContainer_ctor

// @f4 0x141e12760
namespace ns_hkaAnimationPreviewColorContainer_operator_new {
// src: PC_PDB_2019 0x141e12760
class hkaAnimationPreviewColorContainer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaAnimationPreviewColorContainer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkaAnimationPreviewColorContainer_operator_new

// @f4 0x141e12770
namespace ns_hkaAnimationPreviewColorContainer_operator_delete {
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

void hkaAnimationPreviewColorContainer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaAnimationPreviewColorContainer_operator_delete

// @f4 0x141e127c0
namespace ns_hkaAnimationPreviewColorContainer_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkaAnimationPreviewColorContainer_dtor(hkReferencedObject* self);

void* hkaAnimationPreviewColorContainer_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkaAnimationPreviewColorContainer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkaAnimationPreviewColorContainer_scalar_deleting_dtor
