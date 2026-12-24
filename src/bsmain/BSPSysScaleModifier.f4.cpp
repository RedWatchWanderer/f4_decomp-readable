// Functions of bsmain/BSPSysScaleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cfe190
namespace ns_BSPSysScaleModifier_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

class NiObject : public NiRefObject
{
public:
    virtual NiObject* v2();
};

class NiPSysModifier : public NiObject
{
public:
    virtual ~NiPSysModifier() throw();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiPSysModifier* kDest, NiCloningProcess& kCloning) throw();

protected:
    NiPSysModifier() throw();

    char pad10[0x30 - 0x10];
};

// src: RTTI
class BSPSysScaleModifier : public NiPSysModifier
{
public:
    BSPSysScaleModifier() throw() {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    struct CurvePtr
    {
        CurvePtr() throw() : p(0) {}
        NiRefObject* p;
    };
    CurvePtr curve;             // 0x30
};

// src: PC_PDB_2019 0x141cfe190
NiObject* BSPSysScaleModifier::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x3b);
    BSPSysScaleModifier* clone = new BSPSysScaleModifier;
    CopyMembers(clone, kCloning);
    NiRefObject* old = clone->curve.p;
    NiRefObject* incoming = curve.p;
    if (old != incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        clone->curve.p = incoming;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    return clone;
}
}   // namespace ns_BSPSysScaleModifier_CreateClone
