// Functions of Havok/physics/physics/dynamics/material/hknpMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x1414b0950
namespace ns_hknpMaterial_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void* hknpMaterial_ctor_hkFinishLoadedObjectFlag(void* apThis)
{
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis);
	return apThis;
}
}   // namespace ns_hknpMaterial_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414b0970
namespace ns_hknpMaterial_ctor_hknpMaterial {
extern "C" void hkStringPtr_ctor_void(void* self, void* src);
extern "C" void hkStringPtr_operator_assign_hkStringPtr(void* self, void* src);
extern "C" void hkString_memCpy(void* dst, void* src, uint64_t size);

extern "C" void* hknpMaterial_ctor_hknpMaterial(void* self, void* src)
{
    hkStringPtr_ctor_void(self, src);
    hkStringPtr_operator_assign_hkStringPtr(self, src);
    hkString_memCpy(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(src) + 8, 0x48);
    return self;
}
}   // namespace ns_hknpMaterial_ctor_hknpMaterial

// @f4 0x1414b0e10
namespace ns_hknpRefMaterial_ctor {
extern void* hknpRefMaterial_vftable[];
void hknpMaterial_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hknpRefMaterial_ctor(void** apThis)
{
	*apThis = hknpRefMaterial_vftable;
	hknpMaterial_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}
}   // namespace ns_hknpRefMaterial_ctor

// @f4 0x1414b0e40
namespace ns_hknpMaterialDescriptor_ctor {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void* hknpMaterialDescriptor_ctor(void* apThis)
{
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis);
	return apThis;
}
}   // namespace ns_hknpMaterialDescriptor_ctor

// @f4 0x1414b1070
namespace ns_hkRefPtr_hknpRefMaterial_dtor {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// src: reasoned name (releases a Havok reference held through a pointer slot, then clears the slot)
void hkRefPtr_Release(hkReferencedObject** slot)
{
    if (*slot)
        (*slot)->removeReference();
    *slot = 0;
}
}   // namespace ns_hkRefPtr_hknpRefMaterial_dtor

// @f4 0x1414b10d0
namespace ns_hknpRefMaterial_dtor {
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void* apThis);

void hknpRefMaterial_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}
}   // namespace ns_hknpRefMaterial_dtor

// @f4 0x1414b1100
namespace ns_hknpRefMaterial_operator_delete {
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
void hknpRefMaterial_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpRefMaterial_operator_delete

// @f4 0x1414b11d0
namespace ns_hkUFloat8_operator_cast_float {
uint16_t hkUFloat8_getEncodedFloat(uint8_t v);

union FloatBits { uint32_t u; float f; };

struct Src { uint8_t v; float hkUFloat8_operator_cast_float(); };
float Src::hkUFloat8_operator_cast_float()
{
    uint16_t h = hkUFloat8_getEncodedFloat(v);
    FloatBits b;
    b.u = ((uint32_t)h + 0x3b800) << 12;
    return h ? b.f : 0.0f;
}
}   // namespace ns_hkUFloat8_operator_cast_float

// @f4 0x1414b1210
namespace ns_hknpRefMaterial_scalar_deleting_dtor {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    Allocator* allocator;
};

struct Object {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
    char pad0c[0x4];
};

Object* hknpRefMaterial_scalar_deleting_dtor(Object* self, int flags)
{
    char* base = (char*)self;
    hkStringPtr_dtor(base + 0x10);

    *(char**)base = &hkBaseObject_vftable;

    if ((flags & 1) == 0)
        return self;

    uint16_t stored = *(uint16_t*)(base + 0xa);
    uint32_t size;
    if (stored == 0xffff)
        size = 0x60;
    else
        size = stored;

    void* tls = TlsGetValue(*(DWORD*)&hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = *(Allocator**)((char*)tls + 0x58);
    allocator->unk10(base, size);

    return self;
}
}   // namespace ns_hknpRefMaterial_scalar_deleting_dtor
