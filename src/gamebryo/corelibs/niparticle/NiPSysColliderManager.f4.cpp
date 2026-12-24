// Functions of gamebryo/corelibs/niparticle/NiPSysColliderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141c6d0d0
namespace ns_NiPSysColliderManager_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiPSysCollider : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld)
            {
                if (AtomicDecrement(&pOld->m_uiRefCount) == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiPSysModifier_ctor_void_ : public NiObject
{
public:
    NiPSysModifier_ctor_void_() throw();
    void NiPSysModifier_CopyMembers(NiPSysModifier_ctor_void_* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data[0x30 - 0x10];
};

class NiPSysColliderManager : public NiPSysModifier_ctor_void_
{
public:
    NiPSysColliderManager() throw() { m_spColliders.m_pObject = 0; }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiPointer<NiPSysCollider> m_spColliders;     // 0x30
};

// src: PC_PDB_2019 0x141c6d0d0
NiObject* NiPSysColliderManager::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x3e);
    NiPSysColliderManager* pClone = new NiPSysColliderManager;
    NiPSysModifier_CopyMembers(pClone, kCloning);
    if (m_spColliders)
        pClone->m_spColliders = (NiPSysCollider*)m_spColliders->CreateClone(kCloning);
    return pClone;
}
}   // namespace ns_NiPSysColliderManager_CreateClone
