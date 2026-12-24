// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <new>

// @f4 0x141dc46c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkCharProxyController_BeforeWholePhysicsUpdate_UpdateTriggersSeen {
#define BSTARRAY_SPECIAL_MEMBERS

class hkStepInfo {
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    struct ObjectInteraction {
        hkVector4f data[3];
    };
    char pad10[0x34 - 0x10];
    hkUint32 m_collisionFilterInfo;
    char pad38[0xa0 - 0x38];
    hkVector4f m_velocity;
};

class bhkCharacterProxy {
public:
    void Integrate(hkStepInfo &arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *apObjectInteractionsOut);
    hknpCharacterProxy *GetProxy() const {
        return static_cast<hknpCharacterProxy *>(spProxyNP.val());
    }

    char niObject[0x10];
    hkRefPtr<hkReferencedObject> spProxyNP;
    char pad18[8];
    char m_ignoredCollisionStartCollector[0x440 - 0x20];
};

extern const void *BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];   // BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor vtable
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor vtable
struct AlignedAllocatorFunctor {
    const void *const *vtable;
    BSTAlignedHeapArrayAllocatorBase *allocator;
};

template <class T> class BSTAlignedArray : public BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, public BSTArrayBase {
public:
    T *data() { return static_cast<T *>(pBuffer); }
    __forceinline unsigned Add(const T &arItem) {
        AlignedAllocatorFunctor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        unsigned index = AddUninitialized(
            reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor), iAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (data() + index) T(arItem);
        return index;
    }
};

class bhkCharProxyManager {
public:
    struct DeferredHkObjectInteractionsCmd {
        DeferredHkObjectInteractionsCmd() {}
        DeferredHkObjectInteractionsCmd(const DeferredHkObjectInteractionsCmd &);
        hknpCharacterProxy *pProxy;
        hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> ObjectInteractions;
    };
    struct ThreadLocalCharRBDeferredCmds {
        char pad00[0x48];
        BSTAlignedArray<DeferredHkObjectInteractionsCmd> DeferredHkObjectInteractionsCmdA;
    };
};

extern unsigned int bhkWorld_uiNumPhysicsStepsS;
extern float bhkWorld_fStepTimeS;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;   // g_vectorfConstants[HK_QUADREAL_0]

class hknpCharacterProxyListener {
public:
    virtual ~hknpCharacterProxyListener();
    void *pad08;
};

class bhkCharacterController {
public:
    virtual ~bhkCharacterController();
    char pad08[0x150 - 0x8];
    hkStepInfo StepInfo;
    char pad160[0x450 - 0x160];
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    unsigned int NoSupportShapeKey;
    bool bNoStairFixup;
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds *pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc46c0
void bhkCharProxyController::BeforeWholePhysicsUpdate_UpdateTriggersSeen()
{
    float fDeltaTime = static_cast<float>(bhkWorld_uiNumPhysicsStepsS) * bhkWorld_fStepTimeS;
    if (!(fDeltaTime > 0.0f))
        fDeltaTime = bhkWorld_fStepTimeS;
    StepInfo.m_deltaTime = fDeltaTime;
    StepInfo.m_invDeltaTime = fDeltaTime > 0.0f ? 1.0f / fDeltaTime : 0.0f;

    hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *pInteractions = 0;
    if (pDeferredCommands) {
        bhkCharProxyManager::DeferredHkObjectInteractionsCmd cmd;
        cmd.pProxy = Proxy.GetProxy();
        unsigned index = pDeferredCommands->DeferredHkObjectInteractionsCmdA.Add(cmd);
        pInteractions = &pDeferredCommands->DeferredHkObjectInteractionsCmdA.data()[index].ObjectInteractions;
    }

    const hkVector4f savedVelocity = Proxy.GetProxy()->m_velocity;
    Proxy.GetProxy()->m_velocity = g_vectorfConstants_2_m128_f32_0;

    struct CollisionFilterInfo {
        hkUint32 bits;
        hkUint32 layer() const { return bits & 0x7f; }
    };
    const CollisionFilterInfo savedFilterInfo = { Proxy.GetProxy()->m_collisionFilterInfo };
    CollisionFilterInfo filterInfo = savedFilterInfo;
    if (savedFilterInfo.layer() == 0x1e)
        filterInfo.bits |= 0x8000;
    Proxy.GetProxy()->m_collisionFilterInfo = filterInfo.bits;

    Proxy.Integrate(StepInfo, pInteractions);

    Proxy.GetProxy()->m_velocity = savedVelocity;
    Proxy.GetProxy()->m_collisionFilterInfo = savedFilterInfo.bits;
}
}   // namespace ns_bhkCharProxyController_BeforeWholePhysicsUpdate_UpdateTriggersSeen
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
