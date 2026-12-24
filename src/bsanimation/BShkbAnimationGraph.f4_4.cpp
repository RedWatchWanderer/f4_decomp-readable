// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x141620dc0
namespace ns_BShkbAnimationGraph_ActivateImpl {
namespace BShkbHkxDB {
    class ProjectDBData;
}

// A Havok behavior character (0xD8 bytes); its members are not modelled here.
class hkbCharacter
{
    std::aligned_storage<0xD8, 8>::type unk000;
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class BShkbAnimationGraphSwapData;
class hkbGeneratorOutput;
class NiAVObject;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The per-update context a behavior graph runs in.
class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void activate(const hkbContext& context);   // 0x38

    std::aligned_storage<0x1a2, 1>::type unk008;
    hkBool m_isActive;                                  // 0x1aa
};

// The game's physics world; the Havok behavior physics interface it hands to behavior contexts is at 0x30 (name reasoned).
class bhkWorld
{
public:
    std::aligned_storage<0x30, 8>::type unk000;
    hkbPhysicsInterface* pBehaviorPhysicsInterface;     // 0x30
};

class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arGraph);
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100;

// Bases and members of BShkbAnimationGraph (layout from the 2019 PC symbols; unmodelled members are opaque storage).
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;      // 0x378
    unsigned __int64 uiHolderID;                        // 0x380
    NiAVObject* spSkeletonRoot;                         // 0x388 (NiPointer)
    hkbGeneratorOutput* pOutput;                        // 0x390
    hkbGeneratorOutput* pLastOutput;                    // 0x398
    BShkbAnimationGraphSwapData* pSwapData;             // 0x3A0
    float fTimestep;                                    // 0x3A8
    float fCurrentOutputWeight;                         // 0x3AC
    float fPreviousOutputWeight;                        // 0x3B0
    bhkWorld* pPhysicsWorld;                            // 0x3B8
    unsigned short usNumBones;                          // 0x3C0
    bool bDirtyNonTransTargets;                         // 0x3C2
    bool bIsInLoad;                                     // 0x3C3
    bool bIsInActivate;                                 // 0x3C4
    bool bUpdate;                                       // 0x3C5
    bool bGenerate;                                     // 0x3C6
    bool bUseBoneLOD;                                   // 0x3C7
    bool bControlsGamebryoAnimation;                    // 0x3C8
    bool bFootIKEnabled;                                // 0x3C9
    bool bQueuedRelinkGlobalTransitions;                // 0x3CA

public:
    bool ActivateImpl();
};

// src: PC_PDB_2019 0x141620dc0
bool BShkbAnimationGraph::ActivateImpl()
{
    MemoryContextScope memoryContext(0x73);
    if (sphkbBehaviorGraph.val() && !sphkbBehaviorGraph.val()->m_isActive)
    {
        bIsInActivate = true;
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pBehaviorPhysicsInterface : 0, 0);
        sphkbBehaviorGraph.val()->activate(context);
        bIsInActivate = false;
        if (pSwapData)
        {
            BSTSingletonSDMBase_pinstanceS_100->PerformQueuedGlobalTransitionRelink(*this);
            bQueuedRelinkGlobalTransitions = false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_ActivateImpl

// @f4 0x1416216e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BShkbAnimationGraph_ReceiveRequestImpl {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

template <class A, class B> struct BSTTuple;
template <class T> class BSScrapArray;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS_2) { etMemContextS_2 = next; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

struct ScatterTable {
    struct Entry {
        BSFixedString key;
        int value;
        Entry *next;
    };
    unsigned pad00, size, freeCount, capacity, freeIndex, pad14;
    Entry *sentinel;
    void *allocatorPad;
    Entry *entries;
    __forceinline bool find(const BSFixedString &key, int &out) const {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        Entry *found = 0;
        if (entries) {
            Entry *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            out = found->value;
        return exists;
    }
};

namespace BShkbHkxDB {
struct ProjectDBData {
    char pad00[0xa8];
    ScatterTable EventIDMap;
    char padd8[0x150 - 0xd8];
    void *pCharacterData;
};
}

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNode;
class hkbEventPayload;
class hkbContext {
public:
    void *contextState[8];
    hkBool m_eventTriggeredTransition;
    void *physics;
    void *attachments;
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *) throw();
    ~hkbContext() throw();
};

class hkbEventBase {
public:
    int m_id;
    hkbEventPayload *m_payload;
    hkbEventBase(int id) : m_id(id), m_payload(0) {}
    hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
};
class hkbEvent : public hkbEventBase {
public:
    hkbNode *m_sender;
    hkbEvent(int id) : hkbEventBase(id), m_sender(0) {}
    hkbEvent(const hkbEvent &e) : hkbEventBase(e), m_sender(e.m_sender) {}
};

class hkbBehaviorGraph {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void handleEvent(const hkbContext &context, const hkbEvent e);
    char pad08[0x1aa - 8];
    bool m_isActive;
};

class bhkWorld {
public:
    char listenerData[0x30];
    hkbPhysicsInterface *spBehaviorInterface;
};

class BShkbAnimationGraph {
public:
    char pad000[0x1c8];
    char CharacterInstance[0x358 - 0x1c8];
    BSSpinLock SwapDataLock;
    char pad360[0x370 - 0x360];
    BShkbHkxDB::ProjectDBData *pProjectDBData;
    hkbBehaviorGraph *sphkbBehaviorGraph;
    char pad380[0x3b8 - 0x380];
    bhkWorld *pPhysicsWorld;
    char pad3c0[0x3ca - 0x3c0];
    bool bQueuedRelinkGlobalTransitions;

private:
    void UseContextEventQueue(const hkbContext &arContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) throw();
    bool ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue);
};

// src: PC_PDB_2019 0x1416216e0
bool BShkbAnimationGraph::ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) {
    bool bHandled = false;
    MemoryContext memoryContext(0x73);
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive && !bQueuedRelinkGlobalTransitions) {
        if (pProjectDBData->pCharacterData) {
            int iEventID;
            if (pProjectDBData->EventIDMap.find(arRequest, iEventID)) {
                hkbContext context(reinterpret_cast<hkbCharacter *>(CharacterInstance),
                                   pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
                {
                    BSAutoLock<BSSpinLock> lock(SwapDataLock);
                    sphkbBehaviorGraph->handleEvent(context, hkbEvent(iEventID));
                }
                bHandled = context.m_eventTriggeredTransition;
                if (bHandled && apEventQueue)
                    UseContextEventQueue(context, apEventQueue);
            }
        }
    }
    return bHandled;
}
}   // namespace ns_BShkbAnimationGraph_ReceiveRequestImpl
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
