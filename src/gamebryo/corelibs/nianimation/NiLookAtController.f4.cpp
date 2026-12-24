// Functions of gamebryo/corelibs/nianimation/NiLookAtController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c3d1d0
namespace ns_NiLookAtController_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};

class NiAVObject;

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    NiAVObject* pObject;
};

class NiTimeController : public NiObject
{
public:
    NiTimeController();
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& arCloning);
    void SetComputeScaledTime(bool abCompute)
    {
        if (abCompute)
            m_uFlags |= 0x40;
        else
            m_uFlags &= ~0x40;
    }
    unsigned short m_uFlags;
    char cUnk12[0x36];
};

class NiLookAtController : public NiTimeController
{
public:
    NiLookAtController() : m_uLookAtFlags(0)
    {
        SetFlip(false);
        SetAxis(0);
        SetComputeScaledTime(false);
    }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    bool GetFlip() const { return (m_uLookAtFlags & 1) != 0; }
    void SetFlip(bool abFlip)
    {
        if (abFlip)
            m_uLookAtFlags |= 1;
        else
            m_uLookAtFlags &= ~1;
    }
    unsigned short GetAxis() const { return (m_uLookAtFlags & 6) >> 1; }
    void SetAxis(unsigned short ausAxis) { m_uLookAtFlags = (m_uLookAtFlags & ~6) | (ausAxis << 1); }
    void CopyMembers(NiLookAtController* apDest, NiCloningProcess& arCloning)
    {
        NiTimeController::CopyMembers(apDest, arCloning);
        apDest->m_uLookAtFlags = m_uLookAtFlags;
        apDest->SetFlip(GetFlip());
        apDest->SetAxis(GetAxis());
        apDest->m_pkLookAt = m_pkLookAt;
    }
    unsigned short m_uLookAtFlags;
    ObjectPointer m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d1d0
NiObject* NiLookAtController::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x74);
    NiLookAtController* pkClone = new NiLookAtController;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace ns_NiLookAtController_CreateClone
