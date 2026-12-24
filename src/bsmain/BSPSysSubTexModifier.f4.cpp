// Functions of bsmain/BSPSysSubTexModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141cfda20
namespace ns_BSPSysSubTexModifier_CreateClone {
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
    kSubTex = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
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

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSubTexModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSubTexModifier() {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float fStartFrame;
    float fStartFrameFudge;
    float fEndFrame;
    float fLoopStartFrame;
    float fLoopStartFrameFudge;
    float fFrameCount;
    float fFrameCountFudge;
};

// src: PC_PDB_2019 0x141cfda20
NiObject* BSPSysSubTexModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSubTexModifier* clone = new BSPSysSubTexModifier;
    NiPSysModifier::CopyMembers(clone, kCloning);
    clone->fStartFrame = fStartFrame;
    clone->fStartFrameFudge = fStartFrameFudge;
    clone->fEndFrame = fEndFrame;
    clone->fLoopStartFrame = fLoopStartFrame;
    clone->fLoopStartFrameFudge = fLoopStartFrameFudge;
    clone->fFrameCount = fFrameCount;
    clone->fFrameCountFudge = fFrameCountFudge;
    return clone;
}
}   // namespace ns_BSPSysSubTexModifier_CreateClone
