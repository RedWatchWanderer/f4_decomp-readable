// Functions of gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141c7eab0
namespace ns_BSPSysRecycleBoundModifier_CreateClone {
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
class NiAVObject;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysRecycleBoundModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysRecycleBoundModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPoint3 BoundOffset;
    NiPoint3 BoundExtents;
    NiAVObject* spBound;
};

// src: PC_PDB_2019 0x141c7eab0
NiObject* BSPSysRecycleBoundModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    BSPSysRecycleBoundModifier* clone = new BSPSysRecycleBoundModifier;
    NiPSysModifier::CopyMembers(clone, kCloning);
    clone->BoundOffset.x = BoundOffset.x;
    clone->BoundOffset.y = BoundOffset.y;
    clone->BoundOffset.z = BoundOffset.z;
    clone->BoundExtents.x = BoundExtents.x;
    clone->BoundExtents.y = BoundExtents.y;
    clone->BoundExtents.z = BoundExtents.z;
    return clone;
}
}   // namespace ns_BSPSysRecycleBoundModifier_CreateClone
