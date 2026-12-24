// Functions of Havok/physics/physics/classes/reflections/hknpDefaultExternMeshShapeGeometryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05ad0
namespace ns_finishLoadedObjecthknpDefaultExternMeshShapeGeometry {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpDefaultExternMeshShapeGeometry_vftable;

void finishLoadedObjecthknpDefaultExternMeshShapeGeometry(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpDefaultExternMeshShapeGeometry_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpDefaultExternMeshShapeGeometry

// @f4 0x141e05af0
namespace ns_cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry

// @f4 0x141e05b00
namespace ns_getVtablehknpDefaultExternMeshShapeGeometry {
// src: reasoned name

extern unsigned char hknpDefaultExternMeshShapeGeometry_vftable[];

void* getVtablehknpDefaultExternMeshShapeGeometry()
{
    return hknpDefaultExternMeshShapeGeometry_vftable;
}
}   // namespace ns_getVtablehknpDefaultExternMeshShapeGeometry

// @f4 0x141e05b10
namespace ns_hkRefPtr_hkGeometry_ctor {
void* hkRefPtr_hkGeometry_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hkGeometry_ctor

// @f4 0x141e05b20
namespace ns_hknpDefaultExternMeshShapeGeometry_ctor_hkFinishLoadedObjectFlag {
struct DispatchObject { const void* dispatch; };
extern const char hknpDefaultExternMeshShapeGeometry_vftable[];

DispatchObject* hknpDefaultExternMeshShapeGeometry_ctor(DispatchObject* self)
{
    self->dispatch = hknpDefaultExternMeshShapeGeometry_vftable;
    return self;
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e05b30
namespace ns_hknpExternMeshShapeGeometry_ctor {
struct DispatchObject { const void* dispatch; };
extern const char hknpExternMeshShapeGeometry_vftable[];

DispatchObject* hknpExternMeshShapeGeometry_ctor(DispatchObject* self)
{
    self->dispatch = hknpExternMeshShapeGeometry_vftable;
    return self;
}
}   // namespace ns_hknpExternMeshShapeGeometry_ctor

// @f4 0x141e05b40
namespace ns_hkRefPtr_hkGeometry_dtor {
struct hkReferencedObject // src: RTTI
{
    virtual void vfn00() {}
    virtual void vfn08() {}
    virtual void vfn10() {}
    virtual void vfn18() {}

    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_raw;
    };

    void removeReference()
    {
        if ( m_memSizeAndFlags != 0 )
        {
            long cur;
            long next;
            do
            {
                cur = m_raw;
                next = ( cur & ~0xffff ) | ( ( cur - 1 ) & 0xffff );
            }
            while ( _InterlockedCompareExchange( &m_raw, next, cur ) != cur );
            if ( static_cast<uint16_t>( next ) == 0 )
            {
                vfn18();
            }
        }
    }
};

struct hkRefPtr // src: RTTI
{
    hkReferencedObject* m_pntr;

    void hkRefPtr_hkGeometry_dtor();
};

void hkRefPtr::hkRefPtr_hkGeometry_dtor()
{
    if ( m_pntr != nullptr )
    {
        m_pntr->removeReference();
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkGeometry_dtor

// @f4 0x141e05ba0
namespace ns_hknpDefaultExternMeshShapeGeometry_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char hkBaseObject_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hknpDefaultExternMeshShapeGeometry_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_dtor

// @f4 0x141e05c20
namespace ns_hknpDefaultExternMeshShapeGeometry_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpDefaultExternMeshShapeGeometry_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_operator_delete

// @f4 0x141e05c70
namespace ns_hknpExternMeshShapeGeometry_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpExternMeshShapeGeometry_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpExternMeshShapeGeometry_operator_delete

// @f4 0x141e05cd0
namespace ns_hknpDefaultExternMeshShapeGeometry_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141e05cd0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    Heap* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj* m_nameReg;

    void* hknpDefaultExternMeshShapeGeometry_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 32 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hknpDefaultExternMeshShapeGeometry_scalar_deleting_dtor(flags);
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_scalar_deleting_dtor

// @f4 0x141e05d80
namespace ns_hknpExternMeshShapeGeometry_scalar_deleting_dtor {
// hknpExternMeshShapeGeometry::`scalar deleting destructor'  // src: PC_PDB_2019 0x141e05d80

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkBaseObject_vftable[];  // base class vftable

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpExternMeshShapeGeometry base layout  // src: PDB 1.10.155
struct hknpExternMeshShapeGeometry
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

// Destroys the object and, when the flags ask for it, returns its storage to the thread's heap.
hknpExternMeshShapeGeometry* hknpExternMeshShapeGeometry_scalar_deleting_dtor(hknpExternMeshShapeGeometry* self, unsigned int flags)
{
    self->vftable = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x10;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hknpExternMeshShapeGeometry_scalar_deleting_dtor

// @f4 0x141e05de0
namespace ns_hknpDefaultExternMeshShapeGeometry_getNumTriangles {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int hknpDefaultExternMeshShapeGeometry_getNumTriangles(Object* apArg1)
{
    return apArg1->m10->m28;
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_getNumTriangles

// @f4 0x141e05df0
namespace ns_hknpDefaultExternMeshShapeGeometry_getTriangleShapeTag {
struct hkGeometryTriangle { int m_a, m_b, m_c; uint16_t m_material; uint16_t pad; };
template <class T> struct hkArrayBase { T* m_data; int m_size; int m_capacityAndFlags; };
class hkGeometry {
public:
    uint64_t vtbl, refs;
    hkArrayBase<float[4]> m_vertices;              // 10
    hkArrayBase<hkGeometryTriangle> m_triangles;   // 20
};
template <class T> class hkRefPtr { public: T* operator->() const { return m_pntr; } T* m_pntr; };
class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual uint16_t getTriangleShapeTag(int index) const;
    uint64_t refs;
};
class hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry {
public:
    virtual uint16_t getTriangleShapeTag(int index) const;
    hkRefPtr<hkGeometry> m_geometry;   // 10
};

// src: PC_PDB_2019 0x141e05df0
uint16_t hknpDefaultExternMeshShapeGeometry::getTriangleShapeTag(int index) const {
    return m_geometry->m_triangles.m_data[index].m_material;
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_getTriangleShapeTag

// @f4 0x141e05e10
namespace ns_hknpDefaultExternMeshShapeGeometry_getTriangleVertices {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef __m128 hkVector4f;

struct Triangle
{
    int32_t vertex0;
    int32_t vertex1;
    int32_t vertex2;
    uint8_t unknown00c[0x4];
};

struct hkGeometry
{
    uint8_t unknown000[0x10];
    hkVector4f* vertices;
    uint8_t unknown018[0x8];
    Triangle* triangles;
};

struct hknpExternMeshShapeGeometry
{
    uint8_t unknown000[0x10];
};

struct hknpDefaultExternMeshShapeGeometry : hknpExternMeshShapeGeometry
{
    hkGeometry* geometry;
};

void hknpDefaultExternMeshShapeGeometry_getTriangleVertices(const hknpDefaultExternMeshShapeGeometry* object, int index, hkVector4f* verticesOut)
{
    const hkGeometry* geometry = object->geometry;
    verticesOut[0] = geometry->vertices[geometry->triangles[index].vertex0];
    verticesOut[1] = geometry->vertices[geometry->triangles[index].vertex1];
    verticesOut[2] = geometry->vertices[geometry->triangles[index].vertex2];
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_getTriangleVertices

// @f4 0x141e05e70
namespace ns_hknpExternMeshShapeGeometry_isMutable {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpExternMeshShapeGeometry_isMutable()
{
    return false;
}
}   // namespace ns_hknpExternMeshShapeGeometry_isMutable

// @f4 0x142b10500
namespace ns_init_hknpDefaultExternMeshShapeGeometryClass {
extern unsigned char hknpDefaultExternMeshShapeGeometryClass_Members[];
extern unsigned char hknpExternMeshShapeGeometryClass[];
extern unsigned char hknpDefaultExternMeshShapeGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDefaultExternMeshShapeGeometryClass()
{
    hkClass_ctor(hknpDefaultExternMeshShapeGeometryClass, "hknpDefaultExternMeshShapeGeometry", hknpExternMeshShapeGeometryClass, 32, 0, 0, 0, 0, hknpDefaultExternMeshShapeGeometryClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDefaultExternMeshShapeGeometryClass

// @f4 0x142b10570
namespace ns_init_hknpDefaultExternMeshShapeGeometryTypeInfo {
extern const char* hknpDefaultExternMeshShapeGeometryTypeInfo;
extern const char* hknpDefaultExternMeshShapeGeometryTypeInfo_m_scopedName;
extern void* hknpDefaultExternMeshShapeGeometryTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDefaultExternMeshShapeGeometryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDefaultExternMeshShapeGeometryTypeInfo_m_vtable;
extern unsigned __int64 hknpDefaultExternMeshShapeGeometryTypeInfo_m_size;
void* getVtablehknpDefaultExternMeshShapeGeometry();
void finishLoadedObjecthknpDefaultExternMeshShapeGeometry(void* apObject);
void cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry(void* apObject);

void init_hknpDefaultExternMeshShapeGeometryTypeInfo()
{
	void* pType = getVtablehknpDefaultExternMeshShapeGeometry();
	hknpDefaultExternMeshShapeGeometryTypeInfo = "hknpDefaultExternMeshShapeGeometry";
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_scopedName = "!hknpDefaultExternMeshShapeGeometry";
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDefaultExternMeshShapeGeometry;
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry;
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_vtable = pType;
	hknpDefaultExternMeshShapeGeometryTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpDefaultExternMeshShapeGeometryTypeInfo
