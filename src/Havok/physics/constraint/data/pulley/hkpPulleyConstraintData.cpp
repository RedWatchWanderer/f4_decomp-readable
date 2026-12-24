// Functions of Havok/physics/constraint/data/pulley/hkpPulleyConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141930db0
namespace ns_hkpPulleyConstraintData_ctor_void {
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}

    uint32_t m_memSizeAndRefCount;  // +0x08
};

class hkpConstraintData : public hkReferencedObject
{
public:
    hkpConstraintData() { m_userData = 0; }

    uint64_t m_userData;  // +0x10
};

struct hkVector4
{
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

struct hkpConstraintAtom
{
    hkpConstraintAtom(uint16_t type) : m_type(type) {}

    uint16_t m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(3) {}

    hkVector4 m_translationA;  // +0x10
    hkVector4 m_translationB;  // +0x20
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom
{
    hkpPulleyConstraintAtom() : hkpConstraintAtom(0x14) {}

    hkVector4 m_fixedPivotAinWorld;  // +0x10
    hkVector4 m_fixedPivotBinWorld;  // +0x20
    float m_ropeLength;              // +0x30
    float m_leverageOnBodyB;         // +0x34
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        Atoms() {}

        hkpSetLocalTranslationsConstraintAtom m_translations;  // +0x20
        hkpPulleyConstraintAtom m_pulley;                      // +0x50
    };

    hkpPulleyConstraintData();
    virtual ~hkpPulleyConstraintData();

    Atoms m_atoms;  // +0x20
};

// src: PC_PDB_2019 0x141930db0
hkpPulleyConstraintData::hkpPulleyConstraintData()
{
    m_atoms.m_pulley.m_ropeLength = 0.0f;
    m_atoms.m_pulley.m_leverageOnBodyB = 1.0f;
    m_atoms.m_translations.m_translationA.setZero();
    m_atoms.m_translations.m_translationB.setZero();
    m_atoms.m_pulley.m_fixedPivotAinWorld.setZero();
    m_atoms.m_pulley.m_fixedPivotBinWorld.setZero();
}
}   // namespace ns_hkpPulleyConstraintData_ctor_void

// @f4 0x141930e10
namespace ns_hkpPulleyConstraintData_getType {
struct Obj
{
    int hkpPulleyConstraintData_getType();
};

int Obj::hkpPulleyConstraintData_getType()
{
    return 0xf;
}
}   // namespace ns_hkpPulleyConstraintData_getType

// @f4 0x141930e50
namespace ns_hkpPulleyConstraintData_getConstraintInfo {
void hkpConstraintData_getConstraintInfoUtil(void* dest, uint32_t size, const void* src);

void hkpPulleyConstraintData_getConstraintInfo(char* object, const void* src)
{
    hkpConstraintData_getConstraintInfoUtil(object + 0x20, 0x70, src);
}
}   // namespace ns_hkpPulleyConstraintData_getConstraintInfo

// @f4 0x141930e70
namespace ns_hkpPulleyConstraintData_getRuntimeInfo {
// src: PC_PDB_2019 0x141930e70

// A one-byte boolean the engine passes by value.
class hkBool
{
public:
    char m_bool;  // 0x00
};

// The constraint data interface; only the runtime-info fields this function writes are described.
class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        int m_sizeOfExternalRuntime;  // 0x00
        int m_numSolverResults;       // 0x04
    };
};

class hkpPulleyConstraintData
{
public:
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

void hkpPulleyConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    if (wantRuntime.m_bool)
    {
        infoOut.m_numSolverResults = 1;
        infoOut.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        infoOut.m_sizeOfExternalRuntime = 0;
        infoOut.m_numSolverResults = 0;
    }
}
}   // namespace ns_hkpPulleyConstraintData_getRuntimeInfo

// @f4 0x141930e90
namespace ns_hkpPulleyConstraintData_Atoms_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x2e];
    unsigned short m30; // +0x30
};


Object* hkpPulleyConstraintData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 3;
    apArg1->m30 = 0x14;
    return apArg1;
}
}   // namespace ns_hkpPulleyConstraintData_Atoms_ctor

// @f4 0x141930eb0
namespace ns_hkpPulleyConstraintAtom_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkpPulleyConstraintAtom_ctor(Object* apArg1)
{
    apArg1->m0 = 0x14;
    return apArg1;
}
}   // namespace ns_hkpPulleyConstraintAtom_ctor

// @f4 0x141930ec0
namespace ns_hkpPulleyConstraintData_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpPulleyConstraintData_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpPulleyConstraintData_dtor

// @f4 0x141930ed0
namespace ns_hkpPulleyConstraintData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// A constraint holding two bodies on a rope over two pulleys.  src: PC_PDB_2019
class hkpPulleyConstraintData : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// The class allocator: blocks go back to the heap of the calling thread's router.  src: PC_PDB_2019 0x141930ed0
void hkpPulleyConstraintData::operator delete(void* p, size_t nbytes)
{
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSize == 0xffff) ? static_cast<int>(nbytes) : b->m_memSize);
}
}   // namespace ns_hkpPulleyConstraintData_operator_delete

// @f4 0x141930f20
namespace ns_hkpPulleyConstraintData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141930f20

// The constraint data hierarchy and the allocator interface its delete operator frees through are
// not part of the shared headers, so only the shapes this function touches are declared here.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];  // 0x00: stack and temporary allocators of the thread
    hkMemoryAllocator* m_heap;       // 0x58: allocator the router frees to
};

// The block header of an object: the reference count occupies the low half of the count word, the
// upper half records the allocation size (0xFFFF means the delete-expression size applies).
struct hkObjectHeader
{
    void* m_vtable;                     // 0x00
    unsigned __int16 m_referenceCount;  // 0x08
    unsigned __int16 m_allocatedSize;   // 0x0a
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkpConstraintData : public hkBaseObject
{
public:
    virtual ~hkpConstraintData() {}
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    virtual ~hkpPulleyConstraintData() {}

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        const hkObjectHeader* header = static_cast<const hkObjectHeader*>(p);
        unsigned __int64 size = nbytes;
        if (header->m_allocatedSize != 0xffff)
            size = header->m_allocatedSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(p, (int)size);
    }

    struct Atoms
    {
        unsigned char m_data[0x70];  // 0x00
    };

    unsigned char m_unk000[0x18];  // 0x08
    Atoms m_atoms;                 // 0x20
};

// The class is polymorphic, so its destructor pair is emitted together with the table it is reached
// through; the instantiation below pulls that table into this unit.
template <typename T>
void ConstructForTable()
{
    T object;
}

template void ConstructForTable<hkpPulleyConstraintData>();
}   // namespace ns_hkpPulleyConstraintData_scalar_deleting_dtor
