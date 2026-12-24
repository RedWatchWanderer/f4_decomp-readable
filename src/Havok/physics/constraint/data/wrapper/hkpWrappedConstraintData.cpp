// Functions of Havok/physics/constraint/data/wrapper/hkpWrappedConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1419c8a50
namespace ns_hkpWrappedConstraintData_ctor_hkpConstraintData {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};


extern unsigned char hkpWrappedConstraintData_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkpWrappedConstraintData_ctor_hkpConstraintData(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkpWrappedConstraintData_vftable;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m18 = apArg2;
    return apArg1;
}
}   // namespace ns_hkpWrappedConstraintData_ctor_hkpConstraintData

// @f4 0x1419c8ab0
namespace ns_hkpWrappedConstraintData_ctor_hkFinishLoadedObjectFlag {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkpConstraintData_ctor(ConstructedObject* object);

extern const char hkpWrappedConstraintData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkpWrappedConstraintData_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hkpConstraintData_ctor(object);
    object->vtable = &hkpWrappedConstraintData_vftable;
    return object;
}
}   // namespace ns_hkpWrappedConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419c8ae0
namespace ns_hkpWrappedConstraintData_getWrappedConstraintData {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkpWrappedConstraintData_getWrappedConstraintData();
};

void* Unk::hkpWrappedConstraintData_getWrappedConstraintData() {
    return unk18;
}
}   // namespace ns_hkpWrappedConstraintData_getWrappedConstraintData

// @f4 0x1419c8af0
namespace ns_hkpWrappedConstraintData_accessWrappedConstraintData {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkpWrappedConstraintData_accessWrappedConstraintData();
};

void* Unk::hkpWrappedConstraintData_accessWrappedConstraintData() {
    return unk18;
}
}   // namespace ns_hkpWrappedConstraintData_accessWrappedConstraintData

// @f4 0x1419c8b00
namespace ns_hkpWrappedConstraintData_getConstraintInfo {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hkpWrappedConstraintData_getConstraintInfo(Object* apArg1)
{
    apArg1->m18->vf5();
}
}   // namespace ns_hkpWrappedConstraintData_getConstraintInfo

// @f4 0x1419c8b20
namespace ns_hkpWrappedConstraintData_isValid {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* hkpWrappedConstraintData_isValid(Object* apArg1, void* apArg2)
{
    apArg1->m18->vf6(apArg2);
    return apArg2;
}
}   // namespace ns_hkpWrappedConstraintData_isValid

// @f4 0x1419c8b50
namespace ns_hkpWrappedConstraintData_getRuntimeInfo {
// src: PC_PDB_2019 0x1419c8b50

class hkBool
{
public:
    char m_bool;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    struct RuntimeInfo
    {
        int m_sizeOfExternalRuntime;
        int m_numSolverResults;
    };

    // The engine's virtual order is fixed ABI: getRuntimeInfo is slot 18 (vtable + 0x90).
    // The hierarchy's engine header is not part of the shared include set, so the slots this
    // translation unit needs are declared here in order.
    virtual void m_vtableSlot01();
    virtual void m_vtableSlot02();
    virtual void m_vtableSlot03();
    virtual void m_vtableSlot04();
    virtual void m_vtableSlot05();
    virtual void m_vtableSlot06();
    virtual void m_vtableSlot07();
    virtual void m_vtableSlot08();
    virtual void m_vtableSlot09();
    virtual void m_vtableSlot10();
    virtual void m_vtableSlot11();
    virtual void m_vtableSlot12();
    virtual void m_vtableSlot13();
    virtual void m_vtableSlot14();
    virtual void m_vtableSlot15();
    virtual void m_vtableSlot16();
    virtual void m_vtableSlot17();
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;

    unsigned int m_userData;
};

template <typename T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;

private:
    hkRefPtr<hkpConstraintData> m_constraintData;
};

void hkpWrappedConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, infoOut);
}
}   // namespace ns_hkpWrappedConstraintData_getRuntimeInfo

// @f4 0x1419c8b70
namespace ns_hkpWrappedConstraintData_getSolverResults {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
};


void hkpWrappedConstraintData_getSolverResults(Object* apArg1)
{
    apArg1->m18->vf19();
}
}   // namespace ns_hkpWrappedConstraintData_getSolverResults

// @f4 0x1419c8b90
namespace ns_hkpWrappedConstraintData_SetWrappedConstraintData {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkpWrappedConstraintData;

struct hkpWrappedConstraintData
{
    void SetWrappedConstraintData(void* apData);
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

// src: PC_PDB_2019 0x1419c8b90
void hkpWrappedConstraintData::SetWrappedConstraintData(void* apData)
{
    if (apData != 0)
    {
        HkAddReference(apData);
    }
    if (this->m18 != 0)
    {
        HkRemoveReference(this->m18);
    }
    if (apData != 0)
    {
        HkAddReference(apData);
    }
    if (this->m18 != 0)
    {
        HkRemoveReference(this->m18);
    }
    this->m18 = apData;
}
}   // namespace ns_hkpWrappedConstraintData_SetWrappedConstraintData

// @f4 0x1419c8ca0
namespace ns_hkpWrappedConstraintData_operator_delete {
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

void hkpWrappedConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpWrappedConstraintData_operator_delete

// @f4 0x1419c8cf0
namespace ns_hkpWrappedConstraintData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1419c8cf0)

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
    uint64_t f_pre0;
    const hkRefObj* m_nameReg;

    void* hkpWrappedConstraintData_scalar_deleting_dtor(uint32_t flags) {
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
    return w->hkpWrappedConstraintData_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkpWrappedConstraintData_scalar_deleting_dtor
