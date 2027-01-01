// Functions of gamebryo/corelibs/nianimation/NiMultiTargetTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "types/NiBlendTransformInterpolator.h"
#include "MemoryManager.h"

// @f4 0x141c1c4a0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:318
namespace ns_NiMultiTargetTransformController_CreateObject {
// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiInterpController : public NiObject {
protected:
    // NiInterpController::NiInterpController  // src: PC_PDB_2019 0x141c1b820
    NiInterpController();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiMultiTargetTransformController : public NiInterpController {
public:
    NiMultiTargetTransformController() : m_pkBlendInterps(0), m_ppkTargets(0), m_usNumInterps(0) {}
    static NiObject* CreateObject();

    NiBlendTransformInterpolator* m_pkBlendInterps;  // src: reasoned (+0x48)
    void* m_ppkTargets;  // src: reasoned (+0x50)
    uint16_t m_usNumInterps;  // src: reasoned (+0x58)
    uint8_t unk05a;  // src: reasoned (not set by the constructor)
    uint8_t unk05b;  // src: reasoned (not set by the constructor)
    uint32_t unk05c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c1c4a0
NiObject* NiMultiTargetTransformController::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiMultiTargetTransformController), 0, false);
    if (memory) {
        return new (memory) NiMultiTargetTransformController;
    }
    return 0;
}
}   // namespace ns_NiMultiTargetTransformController_CreateObject

// @f4 0x141c1cfa0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:162
namespace ns_NiMultiTargetTransformController_AllocateStorage {
void NiBlendTransformInterpolator_ctor(void*);
void* NiMalloc_uint64(size_t);

struct NiBlendTransformInterpolator
{
    uint64_t mVtable;
    long m_uiRefCount;
    uint8_t padC[0x3C];

    NiBlendTransformInterpolator()
    {
        NiBlendTransformInterpolator_ctor(this);
    }
    ~NiBlendTransformInterpolator() {}

    static void* operator new[](size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
};

struct NiMultiTargetTransformController
{
    uint8_t pad0[0x48];
    NiBlendTransformInterpolator* m_pkBlendInterps;
    void** m_ppkTargets;
    uint16_t m_usNumInterps;

    void AllocateStorage(uint16_t usCount);
};

// src: PC_PDB_2019 0x141c1cfa0
void NiMultiTargetTransformController::AllocateStorage(uint16_t usCount)
{
    m_usNumInterps = usCount;
    if (usCount != 0)
    {
        m_pkBlendInterps = new NiBlendTransformInterpolator[usCount];
        for (uint16_t i = 0; i < usCount; ++i)
        {
            _InterlockedIncrement(&m_pkBlendInterps[i].m_uiRefCount);
        }
        size_t bytes = (size_t)usCount * 8;
        m_ppkTargets = (void**)NiMalloc_uint64(bytes);
        memset(m_ppkTargets, 0, bytes);
    }
}
}   // namespace ns_NiMultiTargetTransformController_AllocateStorage
