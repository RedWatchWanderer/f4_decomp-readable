// Functions of gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include <cfloat>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141c370d0
namespace ns_NiBSplineCompFloatInterpolator_CreateClone {
extern __declspec(thread) int32_t etMemContextS_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

class MemoryManager
{
protected:
    static void __cdecl UpdateInitState(char* aBuffer, unsigned int* aInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool aAligned);

    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class NiCloningProcess;
class NiBSplineData;
class NiBSplineBasisData;

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiBSplineFloatInterpolator : public NiObject
{
public:
    NiBSplineFloatInterpolator(NiBSplineData* pkData, unsigned int uiFloatCP, NiBSplineBasisData* pkBasisData);
    void CopyMembers(NiBSplineFloatInterpolator* pkDest, NiCloningProcess& kCloning);

    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    NiBSplineCompFloatInterpolator()
        : NiBSplineFloatInterpolator(0, 0xFFFF, 0)
    {
        for (unsigned int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiBSplineCompFloatInterpolator* pkDest, NiCloningProcess& kCloning)
    {
        NiBSplineFloatInterpolator::CopyMembers(pkDest, kCloning);
        pkDest->m_afCompScalars[0] = m_afCompScalars[0];
        pkDest->m_afCompScalars[1] = m_afCompScalars[1];
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c370d0
NiObject* NiBSplineCompFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AllocContext context;
    context.Enter(0x74);
    NiBSplineCompFloatInterpolator* pkClone = new NiBSplineCompFloatInterpolator();
    CopyMembers(pkClone, kCloning);
    context.Leave();
    return pkClone;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_CreateClone

// @f4 0x141c37330
namespace ns_NiBSplineCompFloatInterpolator_CreateObject {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned int etMemContextS_2;
class MemoryManager {
public:
    static MemoryManager* GetInstance() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(uint64_t size,unsigned int alignment,bool aligned);
protected:
    static void UpdateInitState(char*,unsigned int*);
};
class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned int value) : saved(etMemContextS_2) { etMemContextS_2=value; }
    ~ScopedMemoryContext() { etMemContextS_2=saved; }
    unsigned int saved;
};
class NiObject { public: virtual ~NiObject(); uint64_t refCount; };
class NiInterpolator : public NiObject { public: float lastTime; };
class NiBSplineData;
class NiBSplineBasisData;
class NiBSplineInterpolator : public NiInterpolator {
public:
    float startTime,endTime;
    NiBSplineData* splineData;
    NiBSplineBasisData* basisData;
};
class NiBSplineFloatInterpolator : public NiBSplineInterpolator {
public:
    NiBSplineFloatInterpolator(NiBSplineData*,unsigned int,NiBSplineBasisData*);
    float floatValue;
    unsigned int floatHandle;
};
class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator {
public:
    NiBSplineCompFloatInterpolator() : NiBSplineFloatInterpolator(0,0xffff,0) {
        for (unsigned int i=0; i<2; ++i) m_afCompScalars[i]=FLT_MAX;
    }
    static NiObject* CreateObject();
    float m_afCompScalars[2];
};
// src: PC_PDB_2019 0x141c37330
NiObject* NiBSplineCompFloatInterpolator::CreateObject() {
    ScopedMemoryContext context(0x74);
    void* storage=MemoryManager::GetInstance()->Allocate(sizeof(NiBSplineCompFloatInterpolator),0,false);
    return storage ? new(storage) NiBSplineCompFloatInterpolator : 0;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_CreateObject
