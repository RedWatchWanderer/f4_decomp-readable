// Functions of Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e04400
namespace ns_finishLoadedObjecthknpCircularSurfaceVelocity {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpCircularSurfaceVelocity_vftable;

void finishLoadedObjecthknpCircularSurfaceVelocity(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpCircularSurfaceVelocity_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpCircularSurfaceVelocity

// @f4 0x141e04420
namespace ns_cleanupLoadedObjecthknpCircularSurfaceVelocity {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCircularSurfaceVelocity(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCircularSurfaceVelocity

// @f4 0x141e04430
namespace ns_getVtablehknpCircularSurfaceVelocity {
// src: reasoned name

extern unsigned char hknpCircularSurfaceVelocity_vftable[];

void* getVtablehknpCircularSurfaceVelocity()
{
    return hknpCircularSurfaceVelocity_vftable;
}
}   // namespace ns_getVtablehknpCircularSurfaceVelocity

// @f4 0x141e04440
namespace ns_hknpCircularSurfaceVelocity_ctor {
struct DispatchObject { const void* dispatch; };
extern const char hknpCircularSurfaceVelocity_vftable[];

DispatchObject* hknpCircularSurfaceVelocity_ctor(DispatchObject* self)
{
    self->dispatch = hknpCircularSurfaceVelocity_vftable;
    return self;
}
}   // namespace ns_hknpCircularSurfaceVelocity_ctor

// @f4 0x141e04450
namespace ns_hknpSurfaceVelocity_ctor {
struct DispatchObject { const void* dispatch; };
extern const char hknpSurfaceVelocity_vftable[];

DispatchObject* hknpSurfaceVelocity_ctor(DispatchObject* self)
{
    self->dispatch = hknpSurfaceVelocity_vftable;
    return self;
}
}   // namespace ns_hknpSurfaceVelocity_ctor

// @f4 0x141e04460
namespace ns_hknpCircularSurfaceVelocity_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hknpCircularSurfaceVelocity_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}
}   // namespace ns_hknpCircularSurfaceVelocity_dtor

// @f4 0x141e04470
namespace ns_hknpCircularSurfaceVelocity_operator_new {
// Returns its second argument unchanged.
void* hknpCircularSurfaceVelocity_operator_new(void* object, void* value)
{
    return value;
}
}   // namespace ns_hknpCircularSurfaceVelocity_operator_new

// @f4 0x141e04480
namespace ns_hknpCircularSurfaceVelocity_operator_delete {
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
void hknpCircularSurfaceVelocity_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCircularSurfaceVelocity_operator_delete

// @f4 0x141e044d0
namespace ns_hknpCircularSurfaceVelocity_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCircularSurfaceVelocity_scalar_deleting_dtor

// @f4 0x142b0fcb0
namespace ns_init_hknpCircularSurfaceVelocityClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCircularSurfaceVelocityClass_Members[];
extern unsigned char hknpSurfaceVelocityClass[];
extern unsigned char hknpCircularSurfaceVelocityClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCircularSurfaceVelocityClass()
{
    hkClass_ctor(hknpCircularSurfaceVelocityClass, "hknpCircularSurfaceVelocity", hknpSurfaceVelocityClass, 0x40,
                  0, 0, 0, 0, hknpCircularSurfaceVelocityClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCircularSurfaceVelocityClass

// @f4 0x142b0fd20
namespace ns_init_hknpCircularSurfaceVelocityTypeInfo {
extern const char* hknpCircularSurfaceVelocityTypeInfo;
extern const char* hknpCircularSurfaceVelocityTypeInfo_m_scopedName;
extern void* hknpCircularSurfaceVelocityTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpCircularSurfaceVelocityTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCircularSurfaceVelocityTypeInfo_m_vtable;
extern unsigned __int64 hknpCircularSurfaceVelocityTypeInfo_m_size;
void* getVtablehknpCircularSurfaceVelocity();
void finishLoadedObjecthknpCircularSurfaceVelocity(void* apObject);
void cleanupLoadedObjecthknpCircularSurfaceVelocity(void* apObject);

void init_hknpCircularSurfaceVelocityTypeInfo()
{
	void* pType = getVtablehknpCircularSurfaceVelocity();
	hknpCircularSurfaceVelocityTypeInfo = "hknpCircularSurfaceVelocity";
	hknpCircularSurfaceVelocityTypeInfo_m_scopedName = "!hknpCircularSurfaceVelocity";
	hknpCircularSurfaceVelocityTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCircularSurfaceVelocity;
	hknpCircularSurfaceVelocityTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCircularSurfaceVelocity;
	hknpCircularSurfaceVelocityTypeInfo_m_vtable = pType;
	hknpCircularSurfaceVelocityTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpCircularSurfaceVelocityTypeInfo
