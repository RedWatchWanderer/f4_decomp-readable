// Functions of Havok/physics/physics/classes/reflections/hkFreeListArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141994850
namespace ns_finishLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations {
void finishLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations()
{
}
}   // namespace ns_finishLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations

// @f4 0x141994860
namespace ns_cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations {
// src: PC_PDB_2019 0x141994860

// The container's scalar deleting destructor releases a reflection-loaded object.
extern "C" void hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection_2(void* p, int flags);

void cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations(void* p)
{
    hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection_2(p, 0);
}
}   // namespace ns_cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations

// @f4 0x141994870
namespace ns_finishLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFree {
void finishLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFree()
{
}
}   // namespace ns_finishLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFree

// @f4 0x141994880
namespace ns_cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFre {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFre(ValueBuffer* buffer)
{
    uint32_t* slot = &buffer->unk08;
    *slot = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 64;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFre

// @f4 0x1419948f0
namespace ns_finishLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8 {
void finishLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8()
{
}
}   // namespace ns_finishLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8

// @f4 0x141994900
namespace ns_cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant {
extern void* hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection(void* object, unsigned int flags);
// src: PC_PDB_2019 0x141994900
void cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance(void* object) { hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection(object, 0); }
}   // namespace ns_cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant

// @f4 0x141994910
namespace ns_hkArray_ctor_hkFreeListArrayReflection {
// src: PC_PDB_2019 0x141994910  hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor_hkFreeListArrayReflection
{
    hkArray_ctor_hkFreeListArrayReflection();
};

hkArray_ctor_hkFreeListArrayReflection::hkArray_ctor_hkFreeListArrayReflection()
{
}
}   // namespace ns_hkArray_ctor_hkFreeListArrayReflection

// @f4 0x141994920
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor {
// src: PC_PDB_2019 0x141994920  hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::hkArrayBase<hkFreeListArrayElement<hknpMaterial> >(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor
{
    hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor();
};

hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor::hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor()
{
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor

// @f4 0x141994930
namespace ns_hkFreeListArray_ctor {
// src: PC_PDB_2019 0x141994930
struct hkFreeListArray_ctor
{
    hkFreeListArray_ctor();
};

hkFreeListArray_ctor::hkFreeListArray_ctor()
{
}
}   // namespace ns_hkFreeListArray_ctor

// @f4 0x141994940
namespace ns_hkFreeListArray_operator_new_hkFreeListArrayReflection {
// src: PC_PDB_2019 0x141994940  static void* hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_operator_new_hkFreeListArrayReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkFreeListArray_operator_new_hkFreeListArrayReflection

// @f4 0x141994950
namespace ns_hkFreeListArray_operator_new_hkFreeListArrayReflection_2 {
// src: PC_PDB_2019 0x141994950  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_operator_new_hkFreeListArrayReflection_2(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkFreeListArray_operator_new_hkFreeListArrayReflection_2

// @f4 0x141994960
namespace ns_hkFreeListArray_operator_new_hkFreeListArrayReflection_3 {
// src: PC_PDB_2019 0x141994960  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_operator_new_hkFreeListArrayReflection_3(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkFreeListArray_operator_new_hkFreeListArrayReflection_3

// @f4 0x141994970
namespace ns_hkFreeListArray_operator_delete_hkFreeListArrayReflection {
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

void hkFreeListArray_operator_delete_hkFreeListArrayReflection(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkFreeListArray_operator_delete_hkFreeListArrayReflection

// @f4 0x1419949b0
namespace ns_hkFreeListArray_operator_delete_hkFreeListArrayReflection_2 {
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

void hkFreeListArray_operator_delete_hkFreeListArrayReflection_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkFreeListArray_operator_delete_hkFreeListArrayReflection_2

// @f4 0x1419949f0
namespace ns_hkFreeListArray_operator_delete_hkFreeListArrayReflection_3 {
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

void hkFreeListArray_operator_delete_hkFreeListArrayReflection_3(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkFreeListArray_operator_delete_hkFreeListArrayReflection_3

// @f4 0x141994a30
namespace ns_hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
}

struct HkAlloc {
    void** vtbl;
    void BlockFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[2])(this, p, sz);
    }
    void BufFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[4])(this, p, sz);
    }
};
extern "C" HkAlloc hkContainerHeapAllocator_s_alloc;

struct HkThreadMem {
    uint8_t pad0[0x58];
    HkAlloc* heapAlloc;
};

struct HkRefObj {
    void** vtbl;
    union {
        long raw;
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        } s;
    } ref;
    void DeleteThis() {
        typedef void (*Fn)(HkRefObj*);
        ((Fn)vtbl[3])(this);
    }
    void RemoveReference() {
        if (ref.s.refCount != 0) {
            long cur, next;
            do {
                cur = ref.raw;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&ref.raw, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct ArrayElem {
    uint8_t pad0[0x50];
    HkRefObj* obj;
    uint8_t pad58[8];
    uint8_t flag60;
    uint8_t pad61[0x1f];
};

struct ArrayOwner {
    ArrayElem* data;
    int32_t size;
    int32_t capAndFlags;
};

extern "C" ArrayOwner* hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection(ArrayOwner* self, uint32_t flags) {
    for (int32_t i = 0; i < self->size; ++i) {
        ArrayElem* e = &self->data[i];
        if (!e->flag60) {
            if (e->obj) {
                e->obj->RemoveReference();
            }
            e->obj = 0;
        }
    }
    int32_t& sizeRef = self->size;
    sizeRef = 0;
    if ((self->capAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator_s_alloc.BufFree(self->data, (self->capAndFlags & 0x3fffffff) * sizeof(ArrayElem));
    }
    self->data = 0;
    self->capAndFlags = 0x80000000;
    if (flags & 1) {
        HkThreadMem* tm = (HkThreadMem*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tm->heapAlloc->BlockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection

// @f4 0x141994c10
namespace ns_hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection_3 {
struct hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hkFreeListArrayElement_hknpMotionProperties;
struct Allocator;
struct ThreadContext;
struct Deleter;

struct hkArray_hkFreeListArrayElement_hknpMotionProperties
{
    hkFreeListArrayElement_hknpMotionProperties* m0;
    int m8;
    int mc;
};

struct hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8
{
    hkArray_hkFreeListArrayElement_hknpMotionProperties m_elements;
    int m_firstFree;
    int pad14;
};

struct Allocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct ThreadContext
{
    uint8_t pad0[0x58];
    Deleter* m58;
};

struct Deleter
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" ThreadContext* (__stdcall *imp_TlsGetValue)(int);

// src: PC_PDB_2019 0x141994c10
void* hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8_ScalarDeletingDestructor(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8* self, unsigned int flags)
{
    int& count = self->m_elements.m8;
    count = 0;
    int capacity = self->m_elements.mc;
    if (capacity >= 0)
    {
        ((Allocator*)hkContainerHeapAllocator_s_alloc)->vf4(self->m_elements.m0, (capacity & 0x3fffffff) * 0x40);
    }
    self->m_elements.m0 = nullptr;
    self->m_elements.mc = 0x80000000;
    if ((flags & 1) != 0)
    {
        ThreadContext* context = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        context->m58->vf2(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkFreeListArray_scalar_deleting_dtor_hkFreeListArrayReflection_3
