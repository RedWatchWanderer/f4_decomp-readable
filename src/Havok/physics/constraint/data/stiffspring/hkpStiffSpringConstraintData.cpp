// Functions of Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14192d150
namespace ns_hkpStiffSpringConstraintData_ctor_void {
// addr: 0x14192d150
// src: RTTI hkpStiffSpringConstraintData, constructor; atom layout reasoned from the stored atom type ids

extern void* hkpStiffSpringConstraintData_vftable[];

struct hkBool
{
    hkBool(bool b) { m_bool = b; }
    hkBool& operator=(bool e) { m_bool = e; return *this; }

    char m_bool;
};

struct hkEnum
{
    hkEnum(int e) : m_storage((uint16_t)e) {}

    uint16_t m_storage;
};

struct hkVector4
{
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

struct hkpConstraintAtom
{
    hkpConstraintAtom(int type) : m_type(type) {}

    hkEnum m_type;   // 00
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(3) {}

    uint8_t pad02[0xe];
    hkVector4 m_translationA;     // 10
    hkVector4 m_translationB;     // 20
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
    hkpSetupStabilizationAtom() : hkpConstraintAtom(0x17), m_enabled(false), m_maxLinImpulse(3.40282e38f), m_maxAngImpulse(3.40282e38f), m_maxAngle(1.8446726e19f) {}

    hkBool m_enabled;  // 02
    uint8_t pad03[0x1];
    float m_maxLinImpulse;     // 04
    float m_maxAngImpulse;     // 08
    float m_maxAngle;          // 0C
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
    hkpStiffSpringConstraintAtom() : hkpConstraintAtom(6) {}

    uint8_t pad02[0x2];
    float m_length;            // 04
    float m_maxLength;         // 08
};

struct Atoms
{
    hkpSetLocalTranslationsConstraintAtom m_pivots;      // 00
    hkpSetupStabilizationAtom m_setupStabilization;      // 30
    hkpStiffSpringConstraintAtom m_spring;               // 40
    uint8_t pad4C[0x4];
};

struct hkpConstraintData
{
    hkpConstraintData() : m_memSizeAndRefCount(0xffff0001), m_userData(0) {}

    void* vftable;                 // 00
    uint32_t m_memSizeAndRefCount; // 08
    uint8_t pad0C[0x4];
    uint64_t m_userData;           // 10
    uint8_t pad18[0x8];
};

struct hkpStiffSpringConstraintBase : public hkpConstraintData
{
    hkpStiffSpringConstraintBase() { vftable = hkpStiffSpringConstraintData_vftable; }
};

struct hkpStiffSpringConstraintData_14192d150 : public hkpStiffSpringConstraintBase
{
    hkpStiffSpringConstraintData_14192d150()
    {
        m_atoms.m_pivots.m_translationA.setZero();
        m_atoms.m_pivots.m_translationB.setZero();
        m_atoms.m_setupStabilization.m_enabled = true;
        m_atoms.m_spring.m_length = 0.0f;
        m_atoms.m_spring.m_maxLength = 0.0f;
    }

    hkpStiffSpringConstraintData_14192d150* hkpStiffSpringConstraintData_ctor_void();

    Atoms m_atoms;       // 20
};

hkpStiffSpringConstraintData_14192d150* hkpStiffSpringConstraintData_14192d150::hkpStiffSpringConstraintData_ctor_void()
{
    this->hkpStiffSpringConstraintData_14192d150::hkpStiffSpringConstraintData_14192d150();
    return this;
}
}   // namespace ns_hkpStiffSpringConstraintData_ctor_void

// @f4 0x14192d1f0
namespace ns_hkpStiffSpringConstraintData_getType {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkpStiffSpringConstraintData_getType()
{
    return 8;
}
}   // namespace ns_hkpStiffSpringConstraintData_getType

// @f4 0x14192d200
namespace ns_hkpStiffSpringConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpStiffSpringConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x4c, apArg2);
}
}   // namespace ns_hkpStiffSpringConstraintData_getConstraintInfo

// @f4 0x14192d220
namespace ns_hkpStiffSpringConstraintData_getRuntimeInfo {
struct hkBool
{
    char m_bool;
};

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime;
    int m_numSolverResults;
};

class hkpStiffSpringConstraintData
{
public:
    void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
};

// src: PC_PDB_2019 0x14192d220
void hkpStiffSpringConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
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
}   // namespace ns_hkpStiffSpringConstraintData_getRuntimeInfo

// @f4 0x14192d240
namespace ns_hkpStiffSpringConstraintData_Atoms_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x2e];
    unsigned short m30; // +0x30
    unsigned char m32; // +0x32
    uint8_t pad33[0x1];
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned short m40; // +0x40
};


Object* hkpStiffSpringConstraintData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 3;
    apArg1->m30 = 0x17;
    (&apArg1->m32)[0] = 0;
    apArg1->m34 = 0x7f7fffee;
    apArg1->m38 = 0x7f7fffee;
    apArg1->m3c = 0x5f7ffff0;
    (&apArg1->m40)[0] = 6;
    return apArg1;
}
}   // namespace ns_hkpStiffSpringConstraintData_Atoms_ctor

// @f4 0x14192d280
namespace ns_hkpSetLocalTranslationsConstraintAtom_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkpSetLocalTranslationsConstraintAtom_ctor(Object* apArg1)
{
    apArg1->m0 = 3;
    return apArg1;
}
}   // namespace ns_hkpSetLocalTranslationsConstraintAtom_ctor

// @f4 0x14192d290
namespace ns_hkpStiffSpringConstraintAtom_ctor {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkpStiffSpringConstraintAtom_ctor(Object* apArg1)
{
    apArg1->m0 = 6;
    return apArg1;
}
}   // namespace ns_hkpStiffSpringConstraintAtom_ctor

// @f4 0x14192d2a0
namespace ns_hkpStiffSpringConstraintData_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpStiffSpringConstraintData_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpStiffSpringConstraintData_dtor

// @f4 0x14192d2b0
namespace ns_hkpStiffSpringConstraintData_operator_delete {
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

void hkpStiffSpringConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpStiffSpringConstraintData_operator_delete

// @f4 0x14192d300
namespace ns_hkpStiffSpringConstraintData_scalar_deleting_dtor {
// hkpStiffSpringConstraintData::`scalar deleting destructor'  // src: PC_PDB_2019 0x14192d300

extern const unsigned char hkBaseObject_vftable[];  // hkBaseObject::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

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

// hkpStiffSpringConstraintData base layout  // src: PDB 1.10.155
struct hkpStiffSpringConstraintData
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
hkpStiffSpringConstraintData* hkpStiffSpringConstraintData_scalar_deleting_dtor(hkpStiffSpringConstraintData* self, char flags)
{
    self->vftable = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x70;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hkpStiffSpringConstraintData_scalar_deleting_dtor
