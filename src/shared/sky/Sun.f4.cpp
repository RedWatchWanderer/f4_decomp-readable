// Functions of shared/sky/Sun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1406599a0
namespace ns_Sun_ctor {
struct RefObj {
    virtual void Unused() = 0;
    virtual void DeleteThis() = 0;
    uint32_t refCount;
};

struct NullRef {
    RefObj* p;
    NullRef() : p(0) {}
};

class SunBase_SkyObject_ctor {
public:
    SunBase_SkyObject_ctor();
    virtual ~SunBase_SkyObject_ctor();
};

static inline void Release(RefObj*& slot)
{
    RefObj* old = slot;
    if (old) {
        slot = 0;
        uint32_t n = _InterlockedDecrement((long*)&old->refCount);
        if (n == 0)
            old->DeleteThis();
    }
}

class Sun : public SunBase_SkyObject_ctor {
public:
    Sun();
    virtual ~Sun();

    RefObj* texture08;
    NullRef unk10;
    NullRef unk18;
    NullRef unk20;
    NullRef unk28;
    NullRef unk30;
    NullRef unk38;
    NullRef unk40;
    uint32_t unk48;
    uint8_t unk4c;
    NullRef unk50;
};

Sun::Sun()

{
    Release(texture08);
    Release(unk10.p);
    Release(unk18.p);
    Release(unk20.p);
    Release(unk28.p);
    Release(unk30.p);
    Release(unk38.p);
    Release(unk40.p);
    unk48 = 0;
    unk4c = 0;
}
}   // namespace ns_Sun_ctor

// @f4 0x14065b8d0
namespace ns_Sun_CalculateSunGlare {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }

class NiCamera;

class BSGeometry
{
public:
    virtual ~BSGeometry();
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void SetFlag(bool abFlag);    // 0x168
};

class BSTriShape : public BSGeometry
{
};

class BSShaderAccumulator
{
public:
    virtual ~BSShaderAccumulator();
    virtual void DeleteThis() throw();
    void DoSunOcclusionQueury(BSGeometry* apGeometry, unsigned int aiTestNumber, NiCamera* apCamera);
    volatile long refCount;           // 0x08
};

struct NiPointer_BSShaderAccumulator
{
    BSShaderAccumulator* ptr;
    NiPointer_BSShaderAccumulator& operator=(BSShaderAccumulator* p)
    {
        BSShaderAccumulator* old = ptr;
        if (old != p)
        {
            if (p)
                AtomicIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

class SkyObject
{
public:
    virtual ~SkyObject();
    char pad08[0x10 - 0x8];
};

class Sun : public SkyObject
{
public:
    void CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator* apAccumulator, NiCamera* apCamera);

    char pad10[0x28 - 0x10];
    BSTriShape* spSunQuery;                     // 0x28
    char pad30[0x4c - 0x30];
    bool bDoOcclusionTests;                     // 0x4c
    char pad4d[0x50 - 0x4d];
    NiPointer_BSShaderAccumulator spSunAccumulator;   // 0x50
};

// src: PC_PDB_2019 0x14065b8d0
void Sun::CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator* apAccumulator, NiCamera* apCamera)
{
    ScopedMemoryContext context(0x5a);
    if (spSunQuery && bDoOcclusionTests && apAccumulator)
    {
        spSunAccumulator = apAccumulator;
        BSTriShape* query = spSunQuery;
        query->SetFlag(false);
        apAccumulator->DoSunOcclusionQueury(query, aiTestNumber, apCamera);
        query->SetFlag(true);
    }
}
}   // namespace ns_Sun_CalculateSunGlare

// @f4 0x1429dbfe0
namespace ns_init_fSunDirXExtreme {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace ns_init_fSunDirXExtreme

// @f4 0x142b71a50
namespace ns_atexit_fSunDirXExtreme {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace ns_atexit_fSunDirXExtreme
