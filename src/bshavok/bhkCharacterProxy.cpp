// Functions of bshavok/bhkCharacterProxy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e1d040
namespace ns_bhkCharacterProxy_GethknpBSWorld {
// The physics world a proxy runs in; this code only reads the previous AABB data.
struct PhysicsWorld
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    const void* previousAabbs;   // 0x38
};

// A character proxy: the physics proxy it drives sits at 0x10.
struct CharacterProxy
{
    uint64_t unk00;
    uint64_t unk08;
    PhysicsWorld* physicsProxy;   // 0x10
};

// Returns the world the character proxy runs in, or null when it has no physics proxy.
const void* bhkCharacterProxy_GethknpBSWorld(const CharacterProxy* proxy)
{
    const PhysicsWorld* world = proxy->physicsProxy;
    if (world != NULL)
        return world->previousAabbs;
    return world;
}
}   // namespace ns_bhkCharacterProxy_GethknpBSWorld

// @f4 0x141e1d060
namespace ns_bhkCharacterProxy_GethknpBSWorldRw {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* bhkCharacterProxy_GethknpBSWorldRw(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x38) : 0; }
}   // namespace ns_bhkCharacterProxy_GethknpBSWorldRw

// @f4 0x141e1d080
namespace ns_bhkCharacterProxy_CleanUp {
extern __declspec(thread) volatile int etMemContextS_2[1];

struct ProxyBase
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

struct Proxy
{
    char pad00[0x20];
    ProxyBase base;
};

// src: PC_PDB_2019 0x141e1d080
void bhkCharacterProxy_CleanUp(Proxy* self)
{
    int saved = etMemContextS_2[0];
    etMemContextS_2[0] = saved;
    self->base.v02();
}
}   // namespace ns_bhkCharacterProxy_CleanUp

// @f4 0x141e1d0c0
namespace ns_bhkCharacterProxy_SyncCharCollectorBodyId {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {
    explicit hknpBodyId(int value) : hkHandle(value) {}
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    hknpBodyId getBodyId() const { return m_bodyId; }

private:
    unsigned char m_initialProxyState[0x20];
    hknpBodyId m_bodyId;
};

class bhkCharacterProxy {
public:
    void SyncCharCollectorBodyId();

private:
    hknpBodyId GethkBodyId() const
    {
        return spCharacterProxy ? spCharacterProxy->getBodyId() : hknpBodyId(hknpBodyId::InvalidValue);
    }

    unsigned char m_baseState[0x10];
    hknpCharacterProxy* spCharacterProxy;
    unsigned char m_collectorState[0x410 - 0x18];
    hknpBodyId m_collectorBodyId;
};

// src: PC_PDB_2019 0x141e1d0c0
void bhkCharacterProxy::SyncCharCollectorBodyId()
{
    m_collectorBodyId = GethkBodyId();
}
}   // namespace ns_bhkCharacterProxy_SyncCharCollectorBodyId

// @f4 0x141e1d100
namespace ns_bhkCharacterProxy_GatherCollectorCollisionObjects {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void bhkCharacterPointCollector_GatherCollisionObjects(void*);

void bhkCharacterProxy_GatherCollectorCollisionObjects(Object* apArg1)
{
    bhkCharacterPointCollector_GatherCollisionObjects(&apArg1->m20);
}
}   // namespace ns_bhkCharacterProxy_GatherCollectorCollisionObjects

// @f4 0x141e1d110
namespace ns_bhkCharacterProxy_ClearCollectorCollisionData {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void bhkCharacterPointCollector_ClearCollisionData(void*);

void bhkCharacterProxy_ClearCollectorCollisionData(Object* apArg1)
{
    bhkCharacterPointCollector_ClearCollisionData(&apArg1->m20);
}
}   // namespace ns_bhkCharacterProxy_ClearCollectorCollisionData

// @f4 0x141e1d120
namespace ns_hknpBSCharacterProxy_ctor {
// Fields set by the hknpBSCharacterProxy constructor.
struct hknpBSCharacterProxy
{
    const void* const* vtable;
    char pad008[0xc8];
    __m128 orientation;
    char pad0e0[0x50];
    void* listener;
    bool registered;
};

extern const void* const hknpBSCharacterProxy_vftable[];  // hknpBSCharacterProxy vtable
extern const __m128 xmm_000000003f8000000000000000000000;

void hknpCharacterProxy_ctor(hknpBSCharacterProxy* proxy);

// src: RTTI (hknpBSCharacterProxy vtable stored after the base constructor)
hknpBSCharacterProxy* hknpBSCharacterProxy_Construct(hknpBSCharacterProxy* proxy)
{
    hknpCharacterProxy_ctor(proxy);
    proxy->orientation = xmm_000000003f8000000000000000000000;
    proxy->listener = 0;
    proxy->registered = false;
    proxy->vtable = hknpBSCharacterProxy_vftable;
    return proxy;
}
}   // namespace ns_hknpBSCharacterProxy_ctor

// @f4 0x141e1d170
namespace ns_hknpBSCharacterProxy_operator_new {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSCharacterProxy_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSCharacterProxy_operator_new

// @f4 0x141e1d1a0
namespace ns_hknpBSCharacterProxy_operator_delete {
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
void hknpBSCharacterProxy_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpBSCharacterProxy_operator_delete

// @f4 0x141e1d1f0
namespace ns_hknpBSCharacterProxy_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpBSCharacterProxy_dtor(void* self);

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
    hknpBSCharacterProxy_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBSCharacterProxy_scalar_deleting_dtor
