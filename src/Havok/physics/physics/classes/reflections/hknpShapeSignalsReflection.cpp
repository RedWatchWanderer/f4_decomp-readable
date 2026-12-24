// Functions of Havok/physics/physics/classes/reflections/hknpShapeSignalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994780
namespace ns_hknpShapeSignals_staticClass {
extern unsigned char hknpShapeSignalsClass[];

void* hknpShapeSignals_staticClass()
{
    return hknpShapeSignalsClass;
}
}   // namespace ns_hknpShapeSignals_staticClass

// @f4 0x141994790
namespace ns_cleanupLoadedObjecthknpShapeSignals {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkSignal_destroy(void*);

void cleanupLoadedObjecthknpShapeSignals(Object* apArg1)
{
    hkSignal_destroy(&apArg1->m8);
    hkSignal_destroy(apArg1);
}
}   // namespace ns_cleanupLoadedObjecthknpShapeSignals

// @f4 0x1419947b0
namespace ns_hknpShapeSignals_operator_delete {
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

void hknpShapeSignals_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpShapeSignals_operator_delete

// @f4 0x1419947f0
namespace ns_hknpShapeSignals_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkSignal_destroy(void* object);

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

void* hknpShapeSignals_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkSignal_destroy((char*)object + 8);
    hkSignal_destroy(object);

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
}   // namespace ns_hknpShapeSignals_scalar_deleting_dtor

// @f4 0x142ae3c90
namespace ns_init_hknpShapeSignalsClass {
extern unsigned char hknpShapeSignalsEnums[];
extern unsigned char hknpShapeSignalsClass_Members[];
extern unsigned char hknpShapeSignalsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpShapeSignalsClass()
{
    hkClass_ctor(hknpShapeSignalsClass, "hknpShapeSignals", 0, 16, 0, 0, hknpShapeSignalsEnums, 1, hknpShapeSignalsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpShapeSignalsClass
