// Functions of Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fae280
namespace ns_hclStaticShadowBuffer_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned int u18;
	unsigned char u1c;
	char pad1d[0x3];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	char pad36[0x2];
	unsigned __int64 u38;
	unsigned int u40;
	unsigned char u44;
	char pad45[0x3];
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 u50;
	unsigned int u58;
	unsigned char u5c;
	char pad5d[0x3];
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
	unsigned int u70;
	unsigned char u74;
	char pad75[0x3];
	unsigned int u78;
};

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
	char pad28[0x20];
	unsigned __int64 u48;
	unsigned int u50;
	char pad54[0x4];
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
	unsigned int u70;
	char pad74[0x4];
	unsigned __int64 u78;
	unsigned int u80;
	char pad84[0x4];
	unsigned __int64 u88;
};

extern void* hclStaticShadowBuffer_vftable[];
void hclBuffer_ctor();

Object* hclStaticShadowBuffer_ctor(Object* apThis, Arg1* apArg1)
{
	hclBuffer_ctor();
	apThis->pVtable = hclStaticShadowBuffer_vftable;
	apThis->u18 = apArg1->u50;
	unsigned __int64 v0 = apArg1->u48;
	apThis->u1c = 0x10;
	apThis->u10 = v0;
	apThis->u20 = 1;
	apThis->u40 = apArg1->u60;
	unsigned __int64 v1 = apArg1->u58;
	apThis->u44 = 0x10;
	apThis->u38 = v1;
	apThis->u48 = 1;
	apThis->u58 = apArg1->u70;
	unsigned __int64 v2 = apArg1->u68;
	apThis->u5c = 0x10;
	apThis->u50 = v2;
	apThis->u60 = 1;
	apThis->u70 = apArg1->u80;
	unsigned __int64 v3 = apArg1->u78;
	apThis->u74 = 0x10;
	apThis->u68 = v3;
	apThis->u78 = 1;
	apThis->u28 = apArg1->u88;
	apThis->u34 = 6;
	apThis->u30 = apArg1->u24;
	apThis->u35 = 1;
	return apThis;
}
}   // namespace ns_hclStaticShadowBuffer_ctor

// @f4 0x141fae340
namespace ns_hclStaticShadowBuffer_dtor {
struct DispatchObject { const void* dispatch; };
extern const char hclStaticShadowBuffer_vftable[];
void hclBuffer_dtor(DispatchObject* self);

void hclStaticShadowBuffer_dtor(DispatchObject* self)
{
    self->dispatch = hclStaticShadowBuffer_vftable;
    hclBuffer_dtor(self);
}
}   // namespace ns_hclStaticShadowBuffer_dtor

// @f4 0x141fae350
namespace ns_hclStaticShadowBuffer_operator_delete {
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
void hclStaticShadowBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclStaticShadowBuffer_operator_delete

// @f4 0x141fae3a0
namespace ns_hclStaticShadowBuffer_scalar_deleting_dtor {
void hclStaticShadowBuffer_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStaticShadowBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStaticShadowBuffer(void* object, uint32_t flags) {
    hclStaticShadowBuffer_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 272 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclStaticShadowBuffer_scalar_deleting_dtor
