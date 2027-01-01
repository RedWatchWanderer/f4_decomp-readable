// Functions of bsmain/BSLagBoneController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141cfe850  bsmain/BSLagBoneController.cpp:47
namespace ns_BSLagBoneController_CreateClone {
enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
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

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};


class NiTimeController : public NiObject
{
private:
    char controllerState[56];
};

class BSLagBoneController : public NiTimeController
{
public:
    __declspec(nothrow) BSLagBoneController();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSLagBoneController* clone, NiCloningProcess& arCloneData);

private:
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe850
NiObject* BSLagBoneController::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kAnimationController);
    BSLagBoneController* pobj = new BSLagBoneController;
    CopyMembers(pobj, arCloneData);
    return pobj;
}
}   // namespace ns_BSLagBoneController_CreateClone

// @f4 0x141cfec00  bsmain/BSLagBoneController.cpp:159
namespace ns_BSLagBoneController_CreateObject {
// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// src: RTTI
class BSLagBoneController : public NiObject {
public:
    // BSLagBoneController::BSLagBoneController  // src: modding community (Buffout 4 PDB)
    BSLagBoneController* BSLagBoneController_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSLagBoneController::CreateObject()
{
    MemoryContextScope context(116);
    void* memory = MemoryManager::Instance().Allocate(0x70, 0, false);  // sizeof(BSLagBoneController)
    if (memory) {
        return static_cast<BSLagBoneController*>(memory)->BSLagBoneController_ctor();
    }
    return 0;
}
}   // namespace ns_BSLagBoneController_CreateObject
