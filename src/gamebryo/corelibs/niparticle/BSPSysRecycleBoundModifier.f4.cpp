// Functions of gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiAVObject.h"

// @f4 0x141c7eab0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:86
namespace ns_BSPSysRecycleBoundModifier_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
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
    BSPSysRecycleBoundModifier* pkObject = new BSPSysRecycleBoundModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->BoundOffset.x = BoundOffset.x;
    pkObject->BoundOffset.y = BoundOffset.y;
    pkObject->BoundOffset.z = BoundOffset.z;
    pkObject->BoundExtents.x = BoundExtents.x;
    pkObject->BoundExtents.y = BoundExtents.y;
    pkObject->BoundExtents.z = BoundExtents.z;
    return pkObject;
}
}   // namespace ns_BSPSysRecycleBoundModifier_CreateClone
