// Functions of Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141f6fb90
namespace ns_hkpCallbackConstraintMotor_clone {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject(const hkReferencedObject&) { m_sizeAndRef = 0xffff0001; }
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    static void operator delete(void* p, size_t nbytes);
    union {
        uint32_t m_sizeAndRef;
        struct { int16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class hkpConstraintMotor : public hkReferencedObject {
public:
    virtual ~hkpConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    signed char m_type;   // 10
};
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    virtual ~hkpLimitedForceConstraintMotor() {}
    float m_minForce;   // 18
    float m_maxForce;   // 1c
};
class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    virtual ~hkpCallbackConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    void (*m_callbackFunc)();   // 20
    uint32_t m_callbackType;    // 28
    uint64_t m_userData0;       // 30
    uint64_t m_userData1;       // 38
    uint64_t m_userData2;       // 40
};

// src: PC_PDB_2019 0x141f6fb90
hkpConstraintMotor* hkpCallbackConstraintMotor::clone() const {
    hkpCallbackConstraintMotor* m = new hkpCallbackConstraintMotor(*this);
    return m;
}
}   // namespace ns_hkpCallbackConstraintMotor_clone

// @f4 0x141f6fcb0
namespace ns_hkpCallbackConstraintMotor_operator_new_u_int64 {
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
void* hkpCallbackConstraintMotor_operator_new_u_int64(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkpCallbackConstraintMotor_operator_new_u_int64
