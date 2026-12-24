// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c5cf60
namespace ns_NiPSysEmitterCtlr_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context)
        : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;
class NiInterpolator;

class NiPSysModifierCtlr : public NiObject
{
protected:
    __declspec(nothrow) NiPSysModifierCtlr();

    unsigned char m_padding00_60[0x60 - 0x10];
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    __declspec(nothrow) NiPSysEmitterCtlr()
        : NiPSysModifierCtlr()
        , m_spEmitterActiveInterpolator(nullptr)
        , m_pkLastBirthRateInterpolator(nullptr)
        , m_fLastScaledTime(-FLT_MAX)
        , fFracParticle(0.0f)
        , m_bLastActive(false)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiPSysEmitterCtlr* clone, NiCloningProcess& kCloning);

    NiInterpolator* m_spEmitterActiveInterpolator;
    NiInterpolator* m_pkLastBirthRateInterpolator;
    volatile float m_fLastScaledTime;
    float fFracParticle;
    bool m_bLastActive;
};

// src: PC_PDB_2019 0x141c5cf60
NiObject* NiPSysEmitterCtlr::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    NiPSysEmitterCtlr* clone = new NiPSysEmitterCtlr;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiPSysEmitterCtlr_CreateClone

// @f4 0x141c5d4c0
namespace ns_NiPSysEmitterCtlr_ctor_char {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* m_pData;   // +0x00
};

// src: PC_PDB_2019 (NiPSysModifierCtlr)
class NiPSysModifierCtlr {
public:
    virtual void Unk00();
    virtual ~NiPSysModifierCtlr();

protected:
    NiPSysModifierCtlr(const BSFixedString& arName);

public:
    uint8_t m_pad008[0x58];   // to +0x60
};

// src: PC_PDB_2019 0x141c5d4c0 (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiPSysEmitterCtlr(const char* pcModifierName);

    void* m_spEmitterActiveInterpolator;   // +0x60
    void* m_pkLastBirthRateInterpolator;   // +0x68

    // volatile so cl keeps the -FLT_MAX store after the zero stores: the game
    // stores 0x60, 0x68, 0x74, 0x78 first, then 0x70.
    volatile float m_fLastScaledTime;      // +0x70

    float fFracParticle;                   // +0x74
    bool m_bLastActive;                    // +0x78
};

// The modifier name is wrapped in a temporary BSFixedString for the base ctor;
// the temporary's destructor makes this an /EHsc-less build in the game (no
// C++ EH state in the target), so the checker takes its no-/EHsc pass.
NiPSysEmitterCtlr::NiPSysEmitterCtlr(const char* pcModifierName)
    : NiPSysModifierCtlr(BSFixedString(pcModifierName))
    , m_spEmitterActiveInterpolator(0)
    , m_pkLastBirthRateInterpolator(0)
    , fFracParticle(0.0f)
    , m_bLastActive(false)
    , m_fLastScaledTime(-3.402823466e+38f)
{
}
}   // namespace ns_NiPSysEmitterCtlr_ctor_char
