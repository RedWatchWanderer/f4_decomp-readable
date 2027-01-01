// Functions of game/ai/animation/BSRagdollContactListenerModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "NiObject.h"
#include <atomic>
#include "MemoryManager.h"
#include <cstdlib>
#include <cstring>
#include "shared/BlockTree.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/SharedObject.h"
#include "shared/TreeBlock.h"
#include "shared/ValueBuffer.h"
#include "shared/ScatterEntry.h"
#include "havok_base.h"
#include "shared/hkBitFieldStorage.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "hknpCollisionTypes.h"
#include "NiPointer.h"
#include "shared/KeyObject.h"
#include "types/BSIRagdollContactListenerModifierSingleton.h"
#include "types/bhkPhysicsSystem.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSFadeNode.h"
#include "TESObjectREFR.h"
#include "types/ExtraDataList.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/hknpEvent.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkClass.h"
#include "types/hknpPhysicsSystem.h"
#include "types/BSRagdollContactListenerModifierInterface.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTBTreePolicy_bhkPhysicsSystem.h"
#include "layout/NiPointer_bhkPhysicsSystem.h"
#include "layout/bhkNPCollisionObject.h"
#include "layout/hknpBodyId.h"

// @f4 0x140f9bc80  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:205
namespace ns_BSRagdollContactListenerModifierInterface_ctor {
class BSRagdollContactListenerModifierInterface;

extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern const void* BSRagdollContactListenerModifierInterface_vftable[];

class BSIRagdollContactListenerModifierSingleton {
public:
    const void* const* vtable;

    BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_ctor();
};

struct SingletonRegistration {
    void Register();
};

// Class names: src: RTTI (vtables stored by this constructor and its base constructor).
class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton,
                                                  public SingletonRegistration {
public:
    BSRagdollContactListenerModifierInterface* BSRagdollContactListenerModifierInterface_ctor();
};

// Publishes the object that owns this registration as the singleton instance.
inline void SingletonRegistration::Register()
{
    BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = static_cast<BSRagdollContactListenerModifierInterface*>(this);
}

// Constructs the interface: base part, singleton registration, then the vtable.
BSRagdollContactListenerModifierInterface* BSRagdollContactListenerModifierInterface::BSRagdollContactListenerModifierInterface_ctor()
{
    BSIRagdollContactListenerModifierSingleton_ctor();
    Register();
    vtable = BSRagdollContactListenerModifierInterface_vftable;
    return this;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_ctor

// @f4 0x140f9bd00  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:291
namespace ns_BSRagdollContactListenerModifierInterface_KillSDM {
// src: PC_PDB_2019 0x140f9bd00
// static void BSRagdollContactListenerModifierInterface::KillSDM()
// (Game/AI/Animation/BSRagdollContactListenerModifierInterface.cpp): forgets the modifier singleton, destroys the
// instance in its static buffer, and clears the contact listener data.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            T* items = (T*)this->GetBuffer();
            unsigned int count = this->size;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// Per-contact listener data (anonymous namespace in the original; destructor ContactListenerData_dtor).
struct ContactListenerData
{
    ~ContactListenerData() { ContactListenerData_dtor(); }
    void ContactListenerData_dtor();

    char data[0x58];
};

extern BSTSmallArray<ContactListenerData, 20> ContactListenerDataA;   // ContactListenerDataA


extern BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_pInstanceS;   // the registered modifier

class BSRagdollContactListenerModifierInterface;
extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;      // pinstanceS

// src: PC_PDB_2019 (BSRagdollContactListenerModifierInterface)
class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton
{
public:
    static void KillSDM();

    void* pSingletonSDM;   // 08 (BSTSingletonSDM part)
};

void BSRagdollContactListenerModifierInterface::KillSDM()
{
    BSIRagdollContactListenerModifierSingleton_pInstanceS = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface->~BSRagdollContactListenerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = 0;
    }
    ContactListenerDataA.Clear(true);
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_KillSDM

// @f4 0x140f9bdb0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:279
// Does nothing (an empty override or callback).
void BSRagdollContactListenerModifierInterface_ProcessQueue()
{
}

// @f4 0x140f9bdc0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:303
namespace ns_BSRagdollContactListenerModifierInterface_ReleaseRagdoll {
// Types the shared headers do not carry yet.  src: PC_PDB_2019 (class names and layouts).




// One node of the set's tree: six subtree links, the six entries they bound (the seventh holds the upper key)
// and the entry count.  src: PC_PDB_2019 (BSTScrapSet<bhkPhysicsSystem*>::Entry, node stride 0x80)
struct RagdollSetNode {
    RagdollSetNode* m_apSubtree[6];
    bhkPhysicsSystem* m_apEntry[7];
    unsigned int m_uiEntryCount;
    unsigned int m_uiDepth;
    RagdollSetNode* m_pNextNode;
    void* m_pSpare;
};

// The physics systems whose ragdoll is still referenced by something else than the object being released.
// src: PC_PDB_2019 (BSTScrapSet<bhkPhysicsSystem*>)
class BSTScrapSet {
public:
    BSTScrapSet() : Map_uiActiveEntry(0), Map_uiAllocatedSize(6), Map_pRoot(0), Map_pAvailNodes(0) {
        RagdollSetNode* pNewNode = static_cast<RagdollSetNode*>(m_alloc.Allocate(sizeof(RagdollSetNode)));
        pNewNode->m_uiEntryCount = 0;
        pNewNode->m_apEntry[0] = 0;
        Map_pRoot = pNewNode;
    }

    bool Contains(bhkPhysicsSystem* apSystem) const;
    void Add(bhkPhysicsSystem* apSystem);

    BSTObjectArenaScrapAlloc m_alloc;
    unsigned int Map_uiActiveEntry;
    unsigned int Map_uiAllocatedSize;
    RagdollSetNode* Map_pRoot;
    RagdollSetNode* Map_pAvailNodes;
};

// One registered contact listener.  src: PC_PDB_2019 (element stride 0x58)
struct ContactListenerData {
    bhkPhysicsSystem* pPhysicsSystem;
    NiAVObject* pObject;
};

// Helpers of this translation unit that the shared map does not bind yet.
bool BSVisit_TraverseScenegraphNPCollision_lambda_79390127(NiAVObject* apObject, void* apFunctor);
bool BSTArray_ConditionalRemove_lambda_fc862017(void* apArray, void* apPredicate, bool abMoveUp);
void BSTBTreePolicy_dtor_bhkPhysicsSystem(void* apSet);

// Visitor that files one ragdoll physics system into the set being released.
struct CollectPhysicsSystem {
    void operator()(bhkPhysicsSystem* apSystem) const { pSet->Add(apSystem); }

    BSTScrapSet* pSet;
};

// Predicate that drops the listener entries of the released object whose physics system has not been collected.
struct RemoveReleasedListener {
    bool operator()(ContactListenerData& arData) const {
        if (arData.pObject != pObject)
            return false;
        if (pSet->Contains(arData.pPhysicsSystem))
            return false;
        *pReleased = true;
        return true;
    }

    bool* pReleased;
    BSTScrapSet* pSet;
    NiAVObject* pObject;
};

class BSRagdollContactListenerModifierInterface {
public:
    static bool ReleaseRagdoll(NiAVObject* ap3d);
};

extern char ContactListenerDataA;
extern BSSpinLock QueueLock;

// src: PC_PDB_2019 0x140f9bdc0
bool BSRagdollContactListenerModifierInterface::ReleaseRagdoll(NiAVObject* ap3d)
{
    bool releasedRagdoll = false;

    // Collect every ragdoll physics system the object still has.
    BSTScrapSet physicsSystemSet;
    CollectPhysicsSystem collectSystem;
    collectSystem.pSet = &physicsSystemSet;
    BSVisit_TraverseScenegraphNPCollision_lambda_79390127(ap3d, &collectSystem);

    // The object itself leaves the listener list; its ragdoll is released once no collected system survives.
    bool bReleasedRagdoll;
    {
        QueueLock.Lock();
        RemoveReleasedListener removeListener;
        removeListener.pReleased = &releasedRagdoll;
        removeListener.pSet = &physicsSystemSet;
        removeListener.pObject = ap3d;
        BSTArray_ConditionalRemove_lambda_fc862017(&ContactListenerDataA, &removeListener, false);
        bReleasedRagdoll = releasedRagdoll;
        QueueLock.Unlock();
    }

    BSTBTreePolicy_dtor_bhkPhysicsSystem(&physicsSystemSet);
    return bReleasedRagdoll;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_ReleaseRagdoll

// @f4 0x140f9c370  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:285
// Reasoned: whether two ids differ in their high 16 bits (the owner is not used).
struct BSRagdollContactListenerModifierInterface_ShouldBodiesCollideImpl_Owner
{
    bool BSRagdollContactListenerModifierInterface_ShouldBodiesCollideImpl(uint32_t uiCollisionFilterInfoA, uint32_t uiCollisionFilterInfoB) const;
};

bool BSRagdollContactListenerModifierInterface_ShouldBodiesCollideImpl_Owner::BSRagdollContactListenerModifierInterface_ShouldBodiesCollideImpl(uint32_t uiCollisionFilterInfoA, uint32_t uiCollisionFilterInfoB) const
{
    return ((uiCollisionFilterInfoA ^ uiCollisionFilterInfoB) & 0xFFFF0000) != 0;
}

// @f4 0x140f9c390  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:64
namespace ns_ShouldBodiesCollide {
struct bhkNPCollisionObject { char pad[0x10]; void* m_pkSceneObject; };
struct BSPointerHandle_TESObjectREFR { uint32_t m0; };

extern "C" {
bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBody(const hknpBody& body);
bool bhkNPCollisionObject_IsTrigger(const bhkNPCollisionObject* object);
BSFadeNode* BSFadeNode_FindParentFadeNode(void* node);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(void* node);
bool ExtraDataList_HasExtra(const ExtraDataList* list, uint8_t index);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* out);
void* ExtraDataList_GetItemDropper(const ExtraDataList* list, uint32_t* out);
}

// src: PC_PDB_2019 0x140f9c390
bool ShouldBodiesCollide(const hknpBody& arRagdollBody, const hknpBody& arOtherBody)
{
    bhkNPCollisionObject* pragdollColObj = bhkNPCollisionObject_Getbhk_hknpBody(arRagdollBody);
    bhkNPCollisionObject* potherColObj = bhkNPCollisionObject_Getbhk_hknpBody(arOtherBody);
    BSFadeNode* pragdollFade = pragdollColObj ? BSFadeNode_FindParentFadeNode(pragdollColObj->m_pkSceneObject) : 0;
    BSFadeNode* potherFade = potherColObj ? BSFadeNode_FindParentFadeNode(potherColObj->m_pkSceneObject) : 0;
    bool result = true;
    if (pragdollFade && potherFade && pragdollFade == potherFade) {
        result = false;
    } else if (potherColObj && bhkNPCollisionObject_IsTrigger(potherColObj)) {
        result = false;
    } else {
        TESObjectREFR* pragdollRefr = TESObjectREFR_FindReferenceFor3D(pragdollFade);
        TESObjectREFR* potherRefr = TESObjectREFR_FindReferenceFor3D(potherFade);
        if (!pragdollRefr || !potherRefr || potherRefr == pragdollRefr) {
        } else if (!ExtraDataList_HasExtra(*(ExtraDataList**)((uint8_t*)potherRefr + 0x100), EXTRA_ITEMDROPPER)) {
        } else {
            ExtraDataList* extra2 = *(ExtraDataList**)((uint8_t*)potherRefr + 0x100);
            uint32_t h1[2]; uint32_t h2[2];
            uint32_t* p1 = (uint32_t*)TESObjectREFR_GetHandle(pragdollRefr, h1);
            uint32_t* p2 = (uint32_t*)ExtraDataList_GetItemDropper(extra2, h2);
            result = *p2 != *p1;
        }
    }
    return result;
}
}   // namespace ns_ShouldBodiesCollide

// @f4 0x140f9c4a0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:89
namespace ns_onManifoldEvent {
// src: PC_PDB_2019 0x140f9c4a0 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class bhkPhysicsSystem;
class hknpBody;
class hknpWorld;
class hknpRagdoll;
struct hknpBinaryBodyEvent;
struct hknpManifoldProcessedEvent;
struct hknpMotionManager;
struct hknpPhysicsSystemData;
struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;

// src: PDB 1.10.155
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

namespace BSContainer
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() {}
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
};

// src: PDB 1.10.155
class hknpBody
{
public:
    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x90 - 0x48];
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
public:
    template <int TMode>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (TMode)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (TMode)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155
class hknpWorld
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155
class hkCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

// src: PDB 1.10.155
struct hknpEvent : public hkCommand
{
    const hknpBinaryBodyEvent& asBinaryBodyEvent() const { return *reinterpret_cast<const hknpBinaryBodyEvent*>(this); }
    const hknpManifoldProcessedEvent& asManifoldProcessedEvent() const { return *reinterpret_cast<const hknpManifoldProcessedEvent*>(this); }
};

// src: PDB 1.10.155
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];
};

// src: PDB 1.10.155
struct hknpEventHandlerInput
{
    hknpBodyId getThisBody(const hknpBinaryBodyEvent& event) const { return event.m_bodyIds[m_bodiesAreReversed]; }
    hknpBodyId getOtherBody(const hknpBinaryBodyEvent& event) const { return event.m_bodyIds[1 - m_bodiesAreReversed]; }

    hknpWorld* m_world;
    uint8_t unknown008[0x18];
    unsigned int m_bodiesAreReversed;
    uint8_t unknown024[0x28 - 0x24];
};

// src: PDB 1.10.155
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    uint8_t unknown008[0x10 - 0x8];
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155
struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    void getManifold(const hknpWorld& arWorld, hkcdManifold4& arManifold) const;

    uint8_t unknown010[0x30 - 0x10];
    hkcdManifold4 m_manifold;
};

// src: PDB 1.10.155
class hknpPhysicsSystem
{
public:
    uint8_t unknown000[0x10];
    hkRefPtr<hknpPhysicsSystemData const> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    uint8_t unknown030[0x40 - 0x30];
};

// src: PDB 1.10.155
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    uint8_t unknown040[0x58 - 0x40];
};

// src: PDB 1.10.155
class BSRagdollContactListenerModifier
{
public:
    uint8_t unknown000[0x70];
    hkBool m_throwEvent;
    uint8_t unknown071[0x78 - 0x71];
};

// src: PDB 1.10.155
class hkBitField
{
public:
    uint8_t unknown000[0x18];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// [&systemContainsBody, ragdollBodyId](const NiPointer<bhkPhysicsSystem>& arspPhysicsSystem) -> BSContainer::ForEachResult
// The function is `anonymous namespace'::onManifoldEvent.
// src: PDB 1.10.155 (the closure class, its captures and its call operator)
class lambda_0290a2ceee75dec5baaa9e9fad7fd72e
{
public:
    lambda_0290a2ceee75dec5baaa9e9fad7fd72e(bool& _SystemContainsBody, const hknpBodyId& _RagdollBodyId)
        : systemContainsBody(_SystemContainsBody), ragdollBodyId(_RagdollBodyId)
    {
    }

    bool& systemContainsBody;
    const hknpBodyId ragdollBodyId;

    BSContainer::ForEachResult operator()(const NiPointer<bhkPhysicsSystem>& arspPhysicsSystem) const;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the member)
template <class TSetLookup, class TSetStored>
struct BSTSetKeyValuePolicy
{
    TSetLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value policy base, pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TTableAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TTableAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TTableAllocator, unsigned int CHUNK>
class BSTScatterTable;

// src: PDB 1.10.155 (BSTSetBase's nested class template SetForEachConstShimFunctor: the member, the constructor with
// its parameter, the call operator); declared at namespace scope because the scatter table's placeholder member that
// takes it is declared before the set template can be complete
template <class TFunctor>
class SetForEachConstShimFunctor
{
public:
    SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const NiPointer<bhkPhysicsSystem>&, const NiPointer<bhkPhysicsSystem>&) const;

    const TFunctor& rFunctor;
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TSetLookup, template <class> class TSetHashPolicy, template <class> class TSetAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TSetLookup, TSetLookup, BSTSetKeyValuePolicy, TSetHashPolicy, TSetAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and ForEach)
template <class TSetTraits>
class BSTSetBase : public TSetTraits, protected TSetTraits::TableType
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        this->ForEachImpl(SetForEachConstShimFunctor<TFunctor>(arFunctor));
    }
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table; the ForEachImpl instance the set visit
// calls, under its placeholder name)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda_0290a2ceee75dec5baaa9e9fad7fd72e>>
    // (src: PDB 1.10.155): the shared map has no name at this address.
    void ForEachImpl(const SetForEachConstShimFunctor<lambda_0290a2ceee75dec5baaa9e9fad7fd72e>& arFunctor) const;

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TTableAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TTableAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TSetLookup, template <class> class TSetHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TSetLookup, TSetHashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end with their bodies as the
// template defines them); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

namespace
{
// src: PDB 1.10.155 (struct, members; the size, 0x58)
struct ContactListenerData
{
    BSTSet<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy> SystemSet;
    hkRefPtr<hknpRagdoll> spRagdoll;
    hkRefPtr<BSRagdollContactListenerModifier> spModifier;
    hkBitField ManifoldProcessedFlagSet;
};

// src: PDB 1.10.155 (ShouldBodiesCollide with its parameters, in the anonymous namespace)
bool ShouldBodiesCollide(const hknpBody& arRagdollBody, const hknpBody& arOtherBody);
}

// ContactListenerDataA (src: PDB 1.10.155), the contact listeners' data, in the anonymous namespace; the shared map
// does not name it, so it is read through its address
extern BSTSmallArray<ContactListenerData, 20> ContactListenerDataA;

namespace
{
// src: PC_PDB_2019 0x140f9c4a0
void onManifoldEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpManifoldProcessedEvent& manifoldEvent = arEvent.asManifoldProcessedEvent(); // Q14: the event viewed as a manifold-processed event at the function's start, kept for the bytes (the PDB lists no such local); without it (the cast at each use, after the world test) the function is the same 524 B but the saved register and the set visitor's shim exchange their two parameter home slots (4 B differ)
    if (!arInput.m_world)
        return;

    hkcdManifold4 manifold;
    manifoldEvent.getManifold(*arInput.m_world, manifold);
    if (manifold.getMinimumDistance().isGreaterZero())
        return;

    const hknpBodyId ragdollBodyId = arInput.getThisBody(manifoldEvent);
    const hknpBody& ragdollBody = arInput.m_world->getBodyUnchecked(ragdollBodyId);
    const hknpBody& otherBody = arInput.m_world->getBodyUnchecked(arInput.getOtherBody(manifoldEvent));
    if (static_cast<unsigned short>(ragdollBody.m_collisionFilterInfo >> 16) ==
        static_cast<unsigned short>(otherBody.m_collisionFilterInfo >> 16))
        return;

    for (BSTArrayIterator<ContactListenerData> it = ContactListenerDataA.begin(), itEnd = ContactListenerDataA.end(); it != itEnd; ++it)
    {
        ContactListenerData& data = *it;
        if (data.spRagdoll)
        {
            if (data.spRagdoll->m_bodyIds.indexOf(ragdollBodyId) != -1)
                data.spModifier->m_throwEvent = ShouldBodiesCollide(ragdollBody, otherBody);
        }
        else
        {
            bool systemContainsBody = false;
            data.SystemSet.ForEach(lambda_0290a2ceee75dec5baaa9e9fad7fd72e(systemContainsBody, ragdollBodyId));
            if (systemContainsBody &&
                ((ragdollBody.m_collisionFilterInfo >> 8) & 0x1f) != 10 &&
                ((ragdollBody.m_collisionFilterInfo >> 8) & 0x1f) != 16)
                data.spModifier->m_throwEvent = ShouldBodiesCollide(ragdollBody, otherBody);
        }
    }
}
}
}   // namespace ns_onManifoldEvent

// @f4 0x140f9c6e0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:108
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_0290a2ce_operator_call {
struct lambda_0290a2ce { bool* systemContainsBody; layout::hknpBodyId ragdollBodyId; };   // the members used here

uint64_t bhkPhysicsSystem_ContainsBodyId(bhkPhysicsSystem*, uint32_t);

bool BSRagdollContactListenerModifierInterfac_lambda_0290a2ce_operator_call(lambda_0290a2ce* self, layout::NiPointer_bhkPhysicsSystem* arspPhysicsSystem)
{
    const uint32_t value1 = self->ragdollBodyId.m_value;
    bhkPhysicsSystem* value2 = arspPhysicsSystem->m_pObject;
    const uint64_t callResult1 = bhkPhysicsSystem_ContainsBodyId(value2, value1);
    const uint64_t value4 = reinterpret_cast<uint64_t>(self->systemContainsBody);
    *reinterpret_cast<uint8_t*>(value4) = static_cast<uint8_t>(callResult1);
    const uint64_t value6 = reinterpret_cast<uint64_t>(self->systemContainsBody);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
    return value7 == static_cast<uint8_t>(0);
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_0290a2ce_operator_call

// @f4 0x140f9c720  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:132
namespace ns_SubscribeToBodyContact {
// src: PC_PDB_2019 0x140f9c720 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class hknpBody;
struct hknpMotionManager;
class hknpWorld;



// src: PDB 1.10.155 (struct and its enumeration with the enumerators); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpEventType
{
    enum Enum
    {
        TRIGGER = 0,
        MANIFOLD_STATUS = 1,
        MANIFOLD_PROCESSED = 2,
        CONTACT_IMPULSE = 3,
        CONTACT_IMPULSE_CLIPPED = 4,
        BINARY_BODY_DEBUG_EVENT = 5,
        USER_BINARY_0 = 6,
        USER_BINARY_1 = 7,
        USER_BINARY_2 = 8,
        USER_BINARY_3 = 9,
        END_OF_BINARY_BODY_EVENT = 10,
        BODY_ACTIVATION = 11,
        BODY_EXITED_BROAD_PHASE = 12,
        LINEAR_INTEGRATION_CLIPPED = 13,
        BODY_BREACHED_EXPANDED_AABB = 14,
        UNARY_BODY_DEBUG_EVENT = 15,
        USER_UNARY_0 = 0x10,
        USER_UNARY_1 = 0x11,
        USER_UNARY_2 = 0x12,
        USER_UNARY_3 = 0x13,
        END_OF_UNARY_BODY_EVENTS = 0x14,
        CONSTRAINT_FORCE = 0x15,
        CONSTRAINT_FORCE_EXCEEDED = 0x16,
        RESERVED_0 = 0x17,
        RESERVED_1 = 0x18,
        RESERVED_2 = 0x19,
        RESERVED_3 = 0x1a
    };
};


// src: PDB 1.10.155 (class, members m_flags and m_collisionFilterInfo, isValid; the layout, 0x90); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBody
{
public:
    unsigned int isValid() const { return m_flags.anyIsSet(3); }

    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x90 - 0x48];
};

// src: PDB 1.10.155 (class, nested template Accessor, the four access methods; the layout, 0x38); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpThreadSafetyCheck
{
public:
    template <int T0>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (T0)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (T0)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (class template, nested Slot, subscribe; the template parameter names are ours); the hknp source is not shipped with the Havok 2014.1.0 SDK
template <class TA, class TB>
class hkSignal2
{
public:
    struct Slot;

    template <class TC>
    Slot* subscribe(TC aFunc, const char* apName);
};

// src: PDB 1.10.155 (struct on hkSignal2); the hknp source is not shipped with the Havok 2014.1.0 SDK
struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

// src: PDB 1.10.155 (class, members m_world, m_motionManager and m_bodies; the layout, 0xc8); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (class, enumeration RebuildCachesMode, methods, members m_bodyManager and m_threadSafetyCheck; the layout, 0x6d0); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 0,
        KEEP_COLLISION_CACHES = 1
    };

    unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return (bodyId.isValid() &&
                bodyId.valueUnchecked() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity()) &&
                m_bodyManager.m_bodies[static_cast<int>(bodyId.value())].isValid()) ? 1 : 0;
    }

    // __forceinline: the game inlines this accessor here and keeps its own copy (82 B, equal to this body); with plain inline the function
    // compiles to 231 bytes against 285, and the PDB records the function with no inline site
    __forceinline const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum aeType, hknpBodyId aBodyId);
    void enableBodyFlags(hknpBodyId aBodyId, hknpCollisionFlags aFlags, RebuildCachesMode aeMode);

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155 (class, base hknpWorld; the layout, 0x730); the hknp source is not shipped with the Havok 2014.1.0 SDK
class hknpBSWorld : public hknpWorld
{
public:
    uint8_t unknown6d0[0x730 - 0x6d0];
};

namespace
{
// src: PC_PDB_2019 0x140f9c4a0 (function name and the parameter names)
void onManifoldEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

// src: PC_PDB_2019 0x140f9c720
bool SubscribeToBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld)
{
    if (!apWorld || !aBodyId.isValid())
        return false;
    if (apWorld->isBodyValid(aBodyId))
    {
        apWorld->getEventSignal(hknpEventType::MANIFOLD_PROCESSED, aBodyId)
            .subscribe(&onManifoldEvent, "BSRagdollContactListenerModifierInterface");
        if (!apWorld->getBodyUnchecked(aBodyId).m_flags.anyIsSet(0x40))
        {
            apWorld->enableBodyFlags(aBodyId, hknpCollisionFlags(0x4000040), hknpWorld::REBUILD_COLLISION_CACHES);
            return true;
        }
    }
    return false;
}
}
}   // namespace ns_SubscribeToBodyContact

// @f4 0x140f9c850  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:152
namespace ns_UnsubscribeFromBodyContact {
struct hknpBodyId
{
    uint32_t m_value;

    bool isValid() const { return m_value != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_value); }
};

struct hknpCollisionFlags
{
    uint32_t m_storage;
};

struct hknpEventType
{
    enum Enum
    {
        kContact = 2
    };
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* func, int funcSize);
};

struct hknpEventSignal : hkSignal
{
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

class hknpBSWorld : public hknpWorld
{
};

extern "C" void onManifoldEvent_hknpEventHandlerInput_hknpEvent();

namespace
{
// src: PC_PDB_2019 0x140f9c850
void UnsubscribeFromBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld, bool aDisableBodyFlag)
{
    if (!apWorld)
    {
        return;
    }
    if (!aBodyId.isValid())
    {
        return;
    }
    if (!apWorld->isBodyValid(aBodyId))
    {
        return;
    }
    hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContact, aBodyId);
    void (*fn)() = &onManifoldEvent_hknpEventHandlerInput_hknpEvent;
    signal.unsubscribeInternal(0, &fn, sizeof(fn));
    if (aDisableBodyFlag)
    {
        hknpCollisionFlags flags;
        flags.m_storage = 0x4000040;
        apWorld->disableBodyFlags(aBodyId, flags, hknpWorld::kRebuildNone);
    }
}
}
}   // namespace ns_UnsubscribeFromBodyContact

// @f4 0x140f9c940  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:168
namespace ns_RevertRagdollState {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<short, short>: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
class BoneIndexMap
{
public:
    struct Entry
    {
        short sKey;
        short sValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const short& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, static_cast<unsigned short>(arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->sKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to arValue; whether the key is in the map.
    __forceinline bool GetAt(const short& arKey, short& arValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->sValue;
        return bFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};


// src: PC_PDB_2019 (NiAVObject)

// src: PC_PDB_2019 (hkClass)

// src: PC_PDB_2019 (hknpBodyId: the body's serial and index)
struct hknpBodyId
{
    enum
    {
        INVALID = 0x7fffffff,
    };

    hknpBodyId(unsigned int auiSerialAndIndex) : m_value(auiSerialAndIndex) {}

    unsigned int m_value;
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld;

// An object attached to the ragdoll; one kind of them remaps bones (names assumed).
class RagdollExtension
{
public:
    virtual ~RagdollExtension();
    virtual void unresolved_vfunc_001();
    virtual const hkClass* GetClassType() const;   // slot 2

    char cData08[0x10 - 0x08];
    BoneIndexMap kBoneRemap;   // 0x10
};

extern const hkClass hkbnpRagdollSkeletonRemapDataClass_sInstance;   // the class of the bone-remapping extension

// The ragdoll's extensions: entries at 0x60, count at 0x68 (names assumed).
struct RagdollExtensionList
{
    char cData00[0x60];
    RagdollExtension** ppExtensions;   // 0x60
    int iExtensionCount;               // 0x68
};

// The ragdoll: its extensions, its world and the body of each bone (names assumed).
struct hknpRagdoll
{
    // The body of a bone, or the invalid body.
    hknpBodyId GetBodyId(short asBone) const
    {
        const int iBody = m_boneToBodyMap_m_data[asBone];
        return iBody != -1 ? m_bodyIds_m_data[iBody] : hknpBodyId(hknpBodyId::INVALID);
    }

    char cData00[0x10];
    RagdollExtensionList* m_data;   // 0x10
    hknpBSWorld* m_world;                    // 0x18
    hknpBodyId* m_bodyIds_m_data;                    // 0x20
    char cData28[0x48 - 0x28];
    int* m_boneToBodyMap_m_data;                       // 0x48
};

// The bones in contact: an array of shorts at 0x30, its count at 0x38 (names assumed).
struct hkbBoneIndexArray
{
    char cData00[0x30];
    short* m_boneIndices_m_data;       // 0x30
    int m_boneIndices_m_size;      // 0x38
};

struct BSRagdollContactListenerModifier
{
    char cData00[0x68];
    hkbBoneIndexArray* m_bones;   // 0x68
};

namespace
{
    // src: PC_PDB_2019 (struct ContactListenerData)
    struct ContactListenerData
    {
        bool IsSubscribed(int aiBone) const { return ((ManifoldProcessedFlagSet_m_storage_m_words_m_data[aiBone >> 5] >> (aiBone & 0x1f)) & 1) != 0; }

        char SystemSet[0x30];
        hknpRagdoll* spRagdoll;          // 0x30
        BSRagdollContactListenerModifier* spModifier;             // 0x38
        unsigned int* ManifoldProcessedFlagSet_m_storage_m_words_m_data;    // 0x40: a bit per bone
    };

    void UnsubscribeFromBodyContact(hknpBodyId aBodyId, hknpBSWorld* apWorld, bool abSubscribed);
    void RevertRagdollState(ContactListenerData& arContactListenerData, NiAVObject* ap3D);
}

// The state handed to the ragdoll's scene graph walk (name assumed).
struct RagdollVisitState
{
    bool bValue;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135(NiAVObject* apObject, RagdollVisitState& arState);

// Stops listening for contacts on the ragdoll's bodies of the contact's bones.
// src: PC_PDB_2019 0x140f9c940
void RevertRagdollState(ContactListenerData& arContactListenerData, NiAVObject* ap3D)
{
    hkbBoneIndexArray* pBoneList = arContactListenerData.spModifier->m_bones;
    hknpRagdoll* pRagdoll = arContactListenerData.spRagdoll;
    if (pRagdoll)
    {
        hknpBSWorld* pworld = pRagdoll->m_world;
        RagdollExtensionList* ragdollSystemRefrA = pRagdoll->m_data;
        RagdollExtension* pboneRemap = 0;
        for (int i = 0; i < ragdollSystemRefrA->iExtensionCount && !pboneRemap; ++i)
        {
            RagdollExtension* pExtension = ragdollSystemRefrA->ppExtensions[i];
            if (pExtension && pExtension->GetClassType() == &hkbnpRagdollSkeletonRemapDataClass_sInstance)
                pboneRemap = ragdollSystemRefrA->ppExtensions[i];
        }

        for (short* pBone = pBoneList->m_boneIndices_m_data, *pEnd = pBoneList->m_boneIndices_m_data + pBoneList->m_boneIndices_m_size; pBone != pEnd; ++pBone)
        {
            short sboneIdx = *pBone;
            short sRemapped;
            if (pboneRemap && pboneRemap->kBoneRemap.GetAt(sboneIdx, sRemapped))
                sboneIdx = sRemapped;
            const hknpBodyId kBodyId = arContactListenerData.spRagdoll->GetBodyId(sboneIdx);
            UnsubscribeFromBodyContact(kBodyId, pworld, arContactListenerData.IsSubscribed(sboneIdx));
        }
    }
    else if (ap3D)
    {
        RagdollVisitState kState = RagdollVisitState();
        BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135(ap3D, kState);
    }
}
}   // namespace ns_RevertRagdollState

// @f4 0x140f9cb00  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:195
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_operator_call {
struct Local18;
struct hknpBodyId;

struct Local18
{
	char pad00[0x8];
};

struct hknpBodyId
{
	unsigned int m_value;
};

hknpBodyId* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
unsigned __int64 bhkNPCollisionObject_AccessWorld(unsigned __int64);
void UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld(unsigned int, unsigned __int64, unsigned char);

unsigned int BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_operator_call(void*, unsigned __int64 apColObj)
{
	Local18 kLocal18;
	hknpBodyId* bodyId = bhkNPCollisionObject_GetBodyId(apColObj, &kLocal18);
	unsigned __int64 accessWorld = bhkNPCollisionObject_AccessWorld(apColObj);
	UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld(bodyId->m_value, accessWorld, 1);
	return BSVisit::Continue;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_operator_call

// @f4 0x140f9cb50  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:198
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_helper_func_cdecl {
struct bhkNPCollisionObject
{
    int BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_helper_func_cdecl();
};

uint32_t* bhkNPCollisionObject_GetBodyId(bhkNPCollisionObject* self, uint64_t* param);
void* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* self);
void UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld(uint32_t id, void* target, bool flag);

int bhkNPCollisionObject::BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_helper_func_cdecl()
{
    uint64_t param;
    uint32_t* id = bhkNPCollisionObject_GetBodyId(this, &param);
    UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld(*id, bhkNPCollisionObject_AccessWorld(this), true);
    return BSVisit::Continue;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_b2dc7135_helper_func_cdecl

// @f4 0x140f9cbd0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:251
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_500810f2_operator_call {
struct Object;
struct NiRefObject;
struct Object3;
struct Object4;
struct BSTScatterTableBase;
struct hknpBodyId;

struct Object
{
    uint8_t pad0[0x20];
    NiRefObject* spSystem; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* rcontactListenerData; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x20];
    void* pTable; // +0x20
};

struct hknpBodyId
{
    int m_value; // +0x0
};


void* SubscribeToBodyContact_hknpBodyId_hknpBSWorld(int, void*);
int BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(void*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem(void*);
void* BSCRC32_GenerateCRC_uint64(void*, void*, int);
hknpBodyId* bhkNPCollisionObject_GetBodyId(Object*, void*);
void* bhkNPCollisionObject_AccessWorld(Object*);

int BSRagdollContactListenerModifierInterfac_lambda_500810f2_operator_call(Object3* apArg1, Object* apArg2)
{
    void* tmp;
    int tmp2;
    char tmp3;
    int tmp4;
    tmp = apArg2->spSystem;
    NiRefObject* value2 = apArg2->spSystem;
    if (apArg2->spSystem != 0)
    {
        void* value = apArg2->spSystem;
        _InterlockedIncrement((long*)&apArg2->spSystem->m_uiRefCount);
        value2 = (NiRefObject*)value;
    }
    BSTScatterTableBase* value3 = (BSTScatterTableBase*)&apArg1->rcontactListenerData->m8;
    BSCRC32_GenerateCRC_uint64(&tmp2, value2, 0);
    int value5 = tmp2;
    int result2 = BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(value3, value3->pTable, tmp2, &tmp, &tmp, &tmp3);
    if (result2 == 0)
    {
        int result4;
        do
        {
            BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem(value3);
            result4 = BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(value3, value3->pTable, value5, &tmp, &tmp, &tmp3);
        } while (result4 == 0);
    }
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    hknpBodyId* result6 = (hknpBodyId*)(bhkNPCollisionObject_GetBodyId(apArg2, &tmp4));
    void* result7 = bhkNPCollisionObject_AccessWorld(apArg2);
    SubscribeToBodyContact_hknpBodyId_hknpBSWorld(result6->m_value, result7);
    return BSVisit::Continue;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_500810f2_operator_call

// @f4 0x140f9cce0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:261
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_ef047d21_operator_call {
struct Object
{
    void* arListener;
    void* arContext;
};

struct Object2
{
    uint8_t pad0[0x30];
    void* spRagdoll;
    void* spModifier;
};

struct Object3
{
    uint8_t m0;
};

extern "C" void RevertRagdollState_ContactListenerData_NiAVObject(void*, void*);
extern "C" void* BShkbAnimationGraph_GetTargetImpl(void*);
extern "C" void* BShkbAnimationGraphHelpers_GetGraphFromContext(void*);

unsigned int BSRagdollContactListenerModifierInterfac_lambda_ef047d21_operator_call(Object* apArg1, Object2* arContactListenerData, Object3* arbRemove)
{
    bool equal = arContactListenerData->spModifier == apArg1->arListener;
    arbRemove->m0 = equal;
    if (equal)
    {
        if (arContactListenerData->spRagdoll != 0)
        {
            RevertRagdollState_ContactListenerData_NiAVObject(arContactListenerData, nullptr);
        }
        else
        {
            void* pgraph = BShkbAnimationGraphHelpers_GetGraphFromContext(apArg1->arContext);
            RevertRagdollState_ContactListenerData_NiAVObject(arContactListenerData, pgraph ? BShkbAnimationGraph_GetTargetImpl(pgraph) : nullptr);
        }
    }
    return arbRemove->m0 == 0;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_ef047d21_operator_call

// @f4 0x140f9cd70  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:308
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_79390127_operator_call {
class BSTScrapSet_bhkPhysicsSystem;
struct lambda_79390127 { BSTScrapSet_bhkPhysicsSystem* physicsSystemSet; };   // the members used here

uint64_t BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet(uint64_t, uint64_t, uint64_t);

uint32_t BSRagdollContactListenerModifierInterfac_lambda_79390127_operator_call(lambda_79390127* self, layout::bhkNPCollisionObject* apColObj)
{
    uint64_t outputValue1;
    bhkPhysicsSystem* value1 = apColObj->spSystem.m_pObject;
    BSTScrapSet_bhkPhysicsSystem* value2 = self->physicsSystemSet;
    outputValue1 = reinterpret_cast<uint64_t>(value1);
    BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet(reinterpret_cast<uint64_t>(value2), reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue1));
    return BSVisit::Continue;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_79390127_operator_call

// @f4 0x140f9cdc0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:316
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_fc862017_operator_call {
struct Object;
struct Object2;
struct BSTScrapSet_bhkPhysicsSystem_ptr;
struct BSTBTreePolicy_Node;
struct Object5;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    void* releasedRagdoll; // +0x0
    BSTScrapSet_bhkPhysicsSystem_ptr* __restrict physicsSystemSet; // +0x8
    void* ap3d; // +0x10
};

struct BSTScrapSet_bhkPhysicsSystem_ptr
{
    uint8_t pad0[0x10];
    BSTBTreePolicy_Node* Map_pRoot; // +0x10
};

struct BSTBTreePolicy_Node
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x37];
    int uiUsedEntries; // +0x68
};

struct Object5
{
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* __restrict m18; // +0x18
};

int BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(void*, void*);
int BSTBTreePolicy_IterateNode_bhkPhysicsSystem(void*, void*);

bool BSRagdollContactListenerModifierInterfac_lambda_fc862017_operator_call(Object2* apArg1, void* arContactListenerData, Object* arbRemove)
{
    void* value2;
    StackObj20 tmp;
    void* tmp2;
    void* value;
    void* value3;
    int32_t value10;
    __int64 value4;
    int value5;
    Object5* cur;
    void* value6;
    (&arbRemove->m0)[0] = 0;
    int cur2;
    (&tmp.m8)[0] = arbRemove;
    value = apArg1->releasedRagdoll;
    value2 = (&apArg1->ap3d)[0];
    (&tmp.m0)[0] = value;
    (&tmp.m10)[0] = arContactListenerData;
    tmp.m18 = value2;
    tmp2 = &tmp;
    if (nullptr != (&apArg1->physicsSystemSet->Map_pRoot)[0])
    {
        value10 = (&apArg1->physicsSystemSet->Map_pRoot->uiUsedEntries)[0];
        if (0 != (&apArg1->physicsSystemSet->Map_pRoot->uiUsedEntries)[0])
        {
            value3 = apArg1->physicsSystemSet;
            unsigned char* hoist0;
            hoist0 = &apArg1->physicsSystemSet->Map_pRoot->m30;
            value5 = apArg1->physicsSystemSet->Map_pRoot->uiUsedEntries;
            value6 = hoist0;
            cur = (Object5*)value6;
            value4 = ((uint8_t*)apArg1->physicsSystemSet->Map_pRoot) - (hoist0);
            cur2 = value5;
            do
            {
                if (!((!cur->m0 || BSTBTreePolicy_IterateNode_bhkPhysicsSystem((&cur->m0)[0], &tmp2) == BSContainer::Continue) && (BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(tmp2, (*(void**)((uint8_t*)cur + value4)))) == 1))
                {
                    goto L_9a;
                }
                cur = (Object5*)(0x8 + ((uint8_t*)cur));
                cur2 = cur2 - 1;
            } while (0 != (cur2));
            if ((&cur->m0)[0] != 0)
            {
                BSTBTreePolicy_IterateNode_bhkPhysicsSystem((&cur->m0)[0], &tmp2);
                L_9a: ;
            }
            value10 = cur2;
        }
    }
    auto t1 = (&arbRemove->m0)[0];
    return (0 == ((t1)));
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_fc862017_operator_call

// @f4 0x140f9ceb0  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:319
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

template <class T>
struct NiPointer {
    NiPointer(T* object) throw() : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() throw()
    {
        if (ptr && AtomicDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    T* ptr;
};

struct BSTScatterTableEntry {
    NiRefObject* Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTable {
    uint32_t pad00;
    uint32_t uiSize;                  // 0x04
    uint32_t uiFree;                 // 0x08
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;          // 0x10
    uint64_t pad18;
    BSTScatterTableEntry* pTable;           // 0x20

    BSTScatterTableEntry* Find(uint32_t hash, NiRefObject* key)
    {
        BSTScatterTableEntry* found = 0;
        if (pTable) {
            BSTScatterTableEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Item == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};


struct Owner {
    uint64_t pad00;
    BSTScatterTable table;              // 0x08
    hknpPhysicsSystem* spRagdoll;         // 0x30
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, NiRefObject* key, uint32_t seed) throw();
class bhkPhysicsSystem : public NiRefObject {
public:
    bool IsSameInstance(hknpPhysicsSystem* apSystem) const throw();
};
void RevertRagdollState_ContactListenerData_NiAVObject(Owner* owner, void* argument) throw();

struct Visitor {
    uint32_t BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(bhkPhysicsSystem* object);

    bool* releasedRagdoll;                         // 0x00
    bool* arbRemove;                        // 0x08
    Owner* arContactListenerData;             // 0x10
    void* ap3d;                     // 0x18
};

// src: PC_PDB_2019 0x140f9ceb0 (lambda operator()(apPhysicsSystem) in BSRagdollContactListenerModifierInterface.cpp;
// the lambda's captures are modelled as a plain functor struct)
uint32_t Visitor::BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(bhkPhysicsSystem* apPhysicsSystem)
{
    hknpPhysicsSystem* filter = arContactListenerData->spRagdoll;
    if (filter) {
        *arbRemove = apPhysicsSystem->IsSameInstance(filter);
    } else {
        NiPointer<NiRefObject> key(apPhysicsSystem);
        Owner* target = arContactListenerData;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, apPhysicsSystem, 0);
        BSTScatterTableEntry* entry = target->table.Find(hash, apPhysicsSystem);
        bool contains = entry != 0;
        if (contains)
            NiPointer<NiRefObject> value(entry->Item);
        *arbRemove = contains;
    }
    if (*arbRemove) {
        *releasedRagdoll = true;
        RevertRagdollState_ContactListenerData_NiAVObject(arContactListenerData, ap3d);
    }
    return *arbRemove == 0;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call

// @f4 0x140f9cff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_3a0ba48c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSRagdollContactListenerModifierInterfac_lambda_3a0ba48c_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_3a0ba48c_operator_call

// @f4 0x140f9d070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_f23b2d73_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSRagdollContactListenerModifierInterfac_lambda_f23b2d73_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_f23b2d73_operator_call

// @f4 0x140f9d100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_ac5c38d7_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BSRagdollContactListenerModifierInterfac_lambda_ac5c38d7_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_ac5c38d7_operator_call

// @f4 0x140f9d150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_ac5c38d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSRagdollContactListenerModifierInterfac_lambda_ac5c38d7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_ac5c38d7_helper_func_cdecl

// @f4 0x140f9d1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_2e8c79bf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSRagdollContactListenerModifierInterfac_lambda_2e8c79bf_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_2e8c79bf_operator_call

// @f4 0x140f9d1f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSRagdollContactListenerModifierInterfac_lambda_2e8c79bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BSRagdollContactListenerModifierInterfac_lambda_2e8c79bf_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSRagdollContactListenerModifierInterfac_lambda_2e8c79bf_helper_func_cdecl

// @f4 0x140f9d220  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiPointer_bhkPhysicsSystem_BSRagdollContactListenerModifierInterfac: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiPointer_bhkPhysicsSystem_BSRagdollContactListenerModifierInterfac(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140f9d240  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NiPointer_bhkPhysicsSystem_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_NiPointer_bhkPhysicsSystem_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_bhkPhysicsSystem_BSIntToType

// @f4 0x140f9d260  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_bhkPhysicsSystem {
extern void BSTBTreePolicy_ClearNode_bhkPhysicsSystem(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_bhkPhysicsSystem(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_bhkPhysicsSystem(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_bhkPhysicsSystem

// @f4 0x140f9d2c0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_bhkPhysicsSystem {
struct BSTBTreePolicy_Node;

struct BSTBTreePolicy {
    char field_00[0xc];
    int uiAllocatedSize;
    char field_10[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_Node {
    char field_00[0x30];
    BSTBTreePolicy_Node* pNodes[7];
    unsigned int uiUsedEntries;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* owner, BSTBTreePolicy_Node* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_bhkPhysicsSystem(BSTBTreePolicy* owner, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = *appNode;
    if (pnode != 0) {
        unsigned int uientry = pnode->uiUsedEntries;
        if (uientry != 0) {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            do {
                BSTBTreePolicy_ClearNode_bhkPhysicsSystem(owner, ppcurr, arFunctor, abFreeMemory);
                ++ppcurr;
                --uientry;
            } while (uientry != 0);
            BSTBTreePolicy_ClearNode_bhkPhysicsSystem(owner, ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, pnode);
            owner->uiAllocatedSize -= 6;
        } else {
            pnode->pNodes[0] = owner->pAvailNodes;
            pnode->uiUsedEntries = 0;
            owner->pAvailNodes = pnode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_bhkPhysicsSystem

// @f4 0x140f9d7b0  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_bhkPhysicsSystem_ForEach_lambda_b0481963 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int uiUsedEntries;                 // 0x68
};

struct BSTScrapSet_bhkPhysicsSystem_ptr {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode_bhkPhysicsSystem(void* object, void** value);
int BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(void* value, void* object);

void BSTScrapSet_bhkPhysicsSystem_ForEach_lambda_b0481963(BSTScrapSet_bhkPhysicsSystem_ptr* owner, void* arFunctor)
{
    void* value = arFunctor;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->uiUsedEntries;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode_bhkPhysicsSystem(*slot, &value) != BSContainer::Continue) {
                        return;
                    }
                }
                if (BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode_bhkPhysicsSystem(*slot, &value);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_bhkPhysicsSystem_ForEach_lambda_b0481963

// @f4 0x140f9d840  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_bhkPhysicsSystem {
void BSTScatterTableBase_ForEachImpl_bhkPhysicsSystem(void* self, void** value);

void BSTSetBase_ForEach_bhkPhysicsSystem(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_bhkPhysicsSystem((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_bhkPhysicsSystem

// @f4 0x140f9d880  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_bhkPhysicsSystem {


struct BSTScatterTableEntry
{
    bhkPhysicsSystem* Item;
    const BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase_ConstIterator
{
    const BSTScatterTableEntry* pCurr;
    const BSTScatterTableEntry* pEnd;

    void Advance()
    {
        do {
            ++pCurr;
        } while (pCurr < pEnd && !pCurr->pNext);
    }
};

struct PhysicsSystemTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeEntryHint;
    const BSTScatterTableEntry* sentinel;
    uint8_t allocatorState;
    const BSTScatterTableEntry* pTable;

    BSTScatterTableBase_ConstIterator Begin() const
    {
        BSTScatterTableBase_ConstIterator iterator = {nullptr, nullptr};
        if (pTable) {
            iterator.pCurr = pTable;
            iterator.pEnd = pTable + capacity;
            while (iterator.pCurr < iterator.pEnd ? iterator.pCurr->pNext == nullptr : false) {
                ++iterator.pCurr;
            }
        }
        return iterator;
    }

    BSTScatterTableBase_ConstIterator End() const
    {
        const BSTScatterTableEntry* end = pTable ? pTable + capacity : nullptr;
        BSTScatterTableBase_ConstIterator iterator = {end, end};
        return iterator;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindPhysicsBody
{
    bool* found;
    hknpBodyId bodyId;

    ForEachResult operator()(bhkPhysicsSystem* const& system) const
    {
        *found = system->ContainsBodyId(bodyId);
        return *found ? kStop : kContinue;
    }
};

struct FindPhysicsBodyShim
{
    const FindPhysicsBody& callback;

    ForEachResult operator()(const BSTScatterTableEntry& entry) const
    {
        return callback(entry.Item);
    }
};

// src: PC_PDB_2019 0x140f9d880
void BSTScatterTableBase_ForEachImpl_bhkPhysicsSystem(const PhysicsSystemTable* table, const FindPhysicsBodyShim& aFunctor)
{
    BSTScatterTableBase_ConstIterator iterator = table->Begin();
    const BSTScatterTableBase_ConstIterator end = table->End();
    ForEachResult result = kContinue;
    for (; iterator.pCurr != end.pCurr && result == kContinue; iterator.Advance()) {
        result = aFunctor(*iterator.pCurr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_bhkPhysicsSystem

// @f4 0x140f9d940  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_bhkPhysicsSystem_BSTSetKeyValuePolicy {



template <class K, class V> struct BSTSetKeyValuePolicy {
    K key;
    const V& GetValue() const { return key; }
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits> class BSTScatterTableKernel : public Traits, public Traits::Hash {
    typedef typename Traits::Key Key;
    typedef typename Traits::Entry Entry;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = &table[hash & (uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

public:
    template <class Out>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, Out& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        const bool result = entry != 0;
        if (result)
            value = entry->GetValue();
        return result;
    }
};

typedef NiPointer<bhkPhysicsSystem> PhysicsSystemPtr;
typedef BSTScatterTableEntry<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy> PhysicsSystemEntry;
typedef BSTScatterTableTraits<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<PhysicsSystemPtr>,
                              BSTScatterTableHeapAllocator<PhysicsSystemEntry>, 8> PhysicsSystemTraits;

// src: PC_PDB_2019 0x140f9d940
template bool BSTScatterTableKernel<PhysicsSystemTraits>::GetAt<PhysicsSystemPtr>(
    const PhysicsSystemEntry*, unsigned int, const PhysicsSystemPtr&, PhysicsSystemPtr&) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkPhysicsSystem_BSTSetKeyValuePolicy

// @f4 0x140f9d9d0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_PreviousValueInvokedDetect {
class bhkPhysicsSystem;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                       BSTScrapSet<bhkPhysicsSystem *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    bhkPhysicsSystemScrapTree;

template <>
class BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                     BSTScrapSet<bhkPhysicsSystem *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef bhkPhysicsSystem *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_bhkPhysicsSystem(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_bhkPhysicsSystem(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the bhkPhysicsSystem * scrap set.
template <>
bool bhkPhysicsSystemScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned uiused = apNode->size;
  unsigned uileft = 0, hi = uiused;
  while (uileft < hi) {
    const unsigned mid = (uileft + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      uileft = mid + 1;
  }
  if (hi < uiused && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *pnextNode = apNode->children[hi];
  if (pnextNode) {
    bool ok = InsertEntry(pnextNode, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (uiused < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_bhkPhysicsSystem(hi, uiused);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = uiused + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_bhkPhysicsSystem(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_bhkPhysicsSystem(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_PreviousValueInvokedDetect

// @f4 0x140f9dcb0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int uiUsedEntries;              // +0x68
};

struct BSTBTreePolicy {
    char pad00[0x08];     // Q4 debt
    int uiActiveEntry;               // +0x08
    int uiAllocatedSize;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* pAvailNodes;   // +0x18
};

struct BSTBTreePolicy_EntryAccum {
    void* Entry;
    void* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint64_t rHandler;
    int uiUniqueKey;
};

extern bool BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_PreviousValueInvokedDetect(BSTBTreePolicy*, Node*, int*, BSTBTreePolicy_EntryAccum*, void*, void*, BSTBTreePolicy_PreviousValueInvokedDetect*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, int);

bool BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_BSTScrapSet(BSTBTreePolicy* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* pnode = *arpNode;
    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    int uiheightModified = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;
    bool bresult = BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_PreviousValueInvokedDetect(self, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified != 0) {
        Node* n = self->pAvailNodes;
        if (n != 0) {
            self->pAvailNodes = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->uiAllocatedSize += 6;
        }
        n->uiUsedEntries = 1;
        n->f30 = pnode;
        n->f00 = accum.Entry;
        n->f38 = accum.pNode;
        *arpNode = n;
    }
    self->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_BSTScrapSet

// @f4 0x140f9dd90  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_bhkPhysicsSystem {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_BSTScrapSet(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_bhkPhysicsSystem(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_BSTScrapSet(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_bhkPhysicsSystem

// @f4 0x140f9de30  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_bhkPhysicsSystem {
int BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(void* a, void* b);

struct Node {
    void* Entries[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_bhkPhysicsSystem(Node* apNode, void** arFunctor)
{
    uint32_t uientry = *(uint32_t*)((uint8_t*)apNode + 0x68);
    int eresult = 1;
    if (uientry != 0)
    {
        Node** ppcurr = (Node**)((uint8_t*)apNode + 0x30);
        void** item = (void**)apNode;
        do
        {
            if (*ppcurr)
            {
                eresult = BSTBTreePolicy_IterateNode_bhkPhysicsSystem(*ppcurr, arFunctor);
                if (eresult != 1)
                    return eresult;
            }
            eresult = BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(*arFunctor, *item);
            if (eresult != 1)
                return eresult;
            ppcurr++;
            item++;
            uientry--;
        } while (uientry != 0);
        if (*ppcurr)
            eresult = BSTBTreePolicy_IterateNode_bhkPhysicsSystem(*ppcurr, arFunctor);
        return eresult;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_bhkPhysicsSystem

// @f4 0x140f9dec0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_bhkPhysicsSystem {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct bhkPhysicsSystem {
    virtual void v0();
    virtual void Destroy();
    int m_uiRefCount;
};

struct BSTScatterTableEntry {
    bhkPhysicsSystem* Item;
    void* pNext;
};

struct BSTScatterTableBase {
    char pad0[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    char pad1[0x10];
    BSTScatterTableEntry* pTable;

    void BSTScatterTableBase_KillTable_NiPointer_bhkPhysicsSystem(void (*callback)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool freeMemory);
};

void BSTScatterTableBase::BSTScatterTableBase_KillTable_NiPointer_bhkPhysicsSystem(void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = pTable;
    if (pentry) {
        uint32_t uisize = uiSize;
        if (uisize) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    bhkPhysicsSystem* r = pentry->Item;
                    pentry->pNext = 0;
                    if (r && AtomicDecrement((long*)&r->m_uiRefCount) == 0)
                        r->Destroy();
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* block = pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            uiSize = 0;
            pTable = 0;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_bhkPhysicsSystem

// @f4 0x140f9df90  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_NiPointer {
struct bhkPhysicsSystem {
    uint64_t unk00;
    volatile long m_uiRefCount;
};

struct NiPointer_bhkPhysicsSystem {
    bhkPhysicsSystem* m_pObject;
    NiPointer_bhkPhysicsSystem(const NiPointer_bhkPhysicsSystem& other) : m_pObject(other.m_pObject) {
        bhkPhysicsSystem* p = other.m_pObject;
        if (p) { _InterlockedIncrement(&p->m_uiRefCount); }
        m_pObject = p;
    }
};

struct BSTScatterTableEntry {
    NiPointer_bhkPhysicsSystem Item;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const NiPointer_bhkPhysicsSystem& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_bhkPhysicsSystem(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, bhkPhysicsSystem* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    int SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t hash, const NiPointer_bhkPhysicsSystem* key);
};

// src: PC_PDB_2019 0x140f9df90
int ScatterTable::SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t auiHashValue, const NiPointer_bhkPhysicsSystem* aKey) {
    int result = 0;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = 1;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item.m_pObject == aKey->m_pObject) {
                    result = -1;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiPointer_bhkPhysicsSystem(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item.m_pObject, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_NiPointer

// @f4 0x140f9e110  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_bhkPhysicsSystem(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_bhkPhysicsSystem(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_NoOpFunctor

// @f4 0x140f9e130  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList {

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const KeyObject* value, uint32_t seed);

// Reference-counted key held by pointer.
struct NiPointer_bhkPhysicsSystem
{
    KeyObject* m_pObject;
};


// Hash table keyed by an object pointer (entries at +0x20).
struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    void* unk18;
    ScatterEntry* pTable;

    int BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(ScatterEntry* table, uint32_t hash, const NiPointer_bhkPhysicsSystem& key, const void* value, const void* extra);
    void BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem();
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList(const NiPointer_bhkPhysicsSystem& key, const void* value, const void* extra);
};

// Inserts the key, growing the table until the insert finds room.
bool BSTScatterTableBase::BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList(const NiPointer_bhkPhysicsSystem& aKey, const void* aValue, const void* arPreviousValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, aKey.m_pObject, 0);
    uint32_t hash = crc;
    int iresult;
    while ((iresult = BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(pTable, hash, aKey, aValue, arPreviousValue)) == 0)
        BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem();
    return iresult == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList

// @f4 0x140f9e1d0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135 {
class SceneNode;

class NiCollisionObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void* GetBody();  // C8

	const uint32_t* bhkNPCollisionObject_GetBodyId(uint32_t& a_out);
	void* bhkNPCollisionObject_AccessWorld();
};

void UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld(uint32_t a_value, void* a_body, bool a_flag);

class NiAVObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual SceneNode* AsNode();  // 20

	uint8_t          unk008[0xF8];
	NiCollisionObject* m_spCollisionObject;  // 100
};

class SceneNode : public NiAVObject
{
public:
	NiAVObject* GetAt(uint32_t a_index) const { return children[a_index]; }

	uint8_t       unk108[0x20];
	NiAVObject** children;    // 128
	uint16_t      capacity;    // 130
	uint16_t      childCount;  // 132
};

uint32_t BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135(NiAVObject* a_object, void* visitor)
{
	uint32_t result = 0;
	if (a_object) {
		NiCollisionObject* collision = a_object->m_spCollisionObject;
		if (collision && collision->GetBody()) {
			uint32_t value;
			const uint32_t* id = collision->bhkNPCollisionObject_GetBodyId(value);
			UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld(*id, collision->bhkNPCollisionObject_AccessWorld(), true);
			result = 0;
		}
		SceneNode* node = a_object->AsNode();
		if (node) {
			uint32_t count = node->childCount;
			for (uint32_t i = 0; i < count && result != 1; ++i)
				result = BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135(node->GetAt(i), visitor);
		}
	}
	return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135

// @f4 0x140f9e2b0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_500810f2 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSRagdollContactListenerModifierInterfac_lambda_500810f2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_500810f2(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            econtrol = BSRagdollContactListenerModifierInterfac_lambda_500810f2_operator_call(visitor, pcolObj);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    Node* item = pnode->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_500810f2(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_500810f2

// @f4 0x140f9e390  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_79390127 {
extern "C" void BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet(void* set, void* a, void* b);

struct NiNode;
struct ColObj {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    uint8_t pad08[0x18];
    void* p20;
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    uint8_t pad08[0xf8];
    ColObj* m_spCollisionObject;
};
struct NiNode : public NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* physicsSystemSet;
    uint32_t operator()(ColObj* c) const {
        void* k = c->p20;
        BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet(physicsSystemSet, &k, &k);
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140f9e390
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        ColObj* pcolObj = apAVObject->m_spCollisionObject;
        if (pcolObj && pcolObj->IsbhkNPCollisionObject()) {
            res = visitor(pcolObj);
        }
        NiNode* pnode = apAVObject->IsNode();
        if (pnode) {
            uint32_t icount = pnode->childrenCount;
            for (uint32_t i = 0; i < icount && res != 1; ++i) {
                NiAVObject* child = pnode->children[i];
                res = Traverse(child, visitor);
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_79390127

// @f4 0x140f9e460  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_unsigned_int {
typedef float Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc_unsigned_int(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* hkMemoryAllocator::hkMemoryAllocator_bufAlloc_unsigned_int(int& reqNumInOut)
{
    const int stride = sizeof(Element);
    int n = reqNumInOut * stride;
    void* p = AllocateBufferWithSize(n);
    reqNumInOut = n / stride;
    return static_cast<Element*>(p);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_unsigned_int

// @f4 0x140f9e4b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor

// @f4 0x140f9e540  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_bhkPhysicsSystem {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_bhkPhysicsSystem(BlockTree* tree, unsigned int auiBaseSize)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_bhkPhysicsSystem

// @f4 0x140f9e590  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_bhkPhysicsSystem {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_bhkPhysicsSystem(BlockTree* tree, unsigned int)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_bhkPhysicsSystem

// @f4 0x140f9e5e0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_bhkPhysicsSystem_BSTScrapSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_bhkPhysicsSystem_BSTScrapSet(BlockTree* tree, unsigned int auiBaseSize)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_bhkPhysicsSystem_BSTScrapSet

// @f4 0x140f9e6d0  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_bhkPhysicsSystem_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_bhkPhysicsSystem_ctor(BlockTree* tree, unsigned int aBaseSize)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_bhkPhysicsSystem_ctor

// @f4 0x140f9e7f0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ContactListenerData_20_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* BSTSmallArray_ContactListenerData_20_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ContactListenerData_20_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTSmallArray_ContactListenerData_20_ctor

// @f4 0x140f9e8b0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_ctor {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct hkArray_unsigned_int {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
hkArray_unsigned_int* hkArray_unsigned_int_hkContainerHeapAllocator_ctor(hkArray_unsigned_int* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = static_cast<int>(hkArray_unsigned_int::kNotOwned);
    int size = n;
    uint32_t* p = n != 0
        ? hkArray_unsigned_int::Allocate(*reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc), n)
        : 0;
    array->m_size = size;
    array->m_data = p;
    array->m_capacityAndFlags = n != 0 ? n : static_cast<int>(hkArray_unsigned_int::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_ctor

// @f4 0x140f9ea50  bscore/BSTArray.inl:155
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_dtor {
extern "C" {
void ContactListenerData_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[88];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[1760];
    };
    uint32_t iSize;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = iSize;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            ContactListenerData_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_dtor

// @f4 0x140f9eb10  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_bhkPhysicsSystem {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTBTreePolicy_ClearNode_bhkPhysicsSystem(BSTBTreePolicy* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* self);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_dtor_bhkPhysicsSystem();
};

void BSTBTreePolicy::BSTBTreePolicy_dtor_bhkPhysicsSystem() {
    Node* r = pRoot;
    if (r != nullptr) {
        uint32_t n = r->uiUsedEntries;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_bhkPhysicsSystem(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_bhkPhysicsSystem(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = pAvailNodes; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_bhkPhysicsSystem

// @f4 0x140f9ebf0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class bhkPhysicsSystem
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry
{
    bhkPhysicsSystem* ref;      // 0x00
    void* object;                   // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem(Entry* self, Entry* entry);

struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;                 // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry* pTable;       // 0x20

    void BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem();
};

void BSTScatterTableBase::BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem()
{
    Entry* e = pTable;
    if (e)
    {
        uint32_t n = uiSize;
        if (n)
        {
            do
            {
                --n;
                if (e->object)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem(e, e);
                    bhkPhysicsSystem* ref = e->ref;
                    e->object = 0;
                    if (ref && AtomicDecrement(&ref->refCount) == 0)
                        ref->DeleteThis();
                }
                ++e;
            } while (n);
        }
        Entry* memory = pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
        uiSize = 0;
        pad08 = 0;
        pTable = 0;
        pad0c = 0;
    }
    else
    {
        uiSize = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem

// @f4 0x140f9edc0  Havok/common/base/container/bitfield/hkBitField.inl:69
namespace ns_hkBitFieldBase_dtor_hkBitFieldStorage {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkBitFieldBase_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkBitFieldBase_dtor_hkBitFieldStorage

// @f4 0x140f9ee20
namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_dtor {
struct hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator {
    void* m_words_m_data;
    int32_t m_words_m_size;
    int32_t m_words_m_capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_dtor(hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator* array) {
    const int32_t capacityAndFlags = array->m_words_m_capacityAndFlags;
    array->m_words_m_size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->m_words_m_data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->m_words_m_data = nullptr;
    array->m_words_m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x140f9ee80  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_BSRagdollContactListenerModifier_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->deleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_BSRagdollContactListenerModifier_dtor

// @f4 0x140f9eee0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpRagdoll_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->deleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpRagdoll_dtor

// @f4 0x140f9ef50
namespace ns_ContactListenerData_dtor {
struct hkReferencedObject {
 virtual void Delete(unsigned); virtual void slot1(); virtual void getClassType(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};
inline void Reset(hkReferencedObject*& ptr) { if(ptr)ptr->Drop();ptr=0; }

struct Heap;struct HeapVtable{void* s0;void* s1;void* s2;void* s3;void(*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int bytes){vtable->Free(this,p,bytes);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct hkArray_unsigned_int {void* m_data;int m_size,m_capacityAndFlags;void Clear(){m_size=0;if(m_capacityAndFlags>=0)hkContainerHeapAllocator_s_alloc.Free(m_data,(m_capacityAndFlags&0x3fffffff)*4);m_data=0;m_capacityAndFlags=0x80000000u;}};
struct Part_BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem {char bytes[0x28];void BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem();};
struct ContactListenerData {void* first;Part_BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem part;hkReferencedObject* spRagdoll;hkReferencedObject* spModifier;hkArray_unsigned_int ManifoldProcessedFlagSet_m_storage_m_words;void ContactListenerData_dtor();};
void ContactListenerData::ContactListenerData_dtor(){ManifoldProcessedFlagSet_m_storage_m_words.Clear();Reset(spModifier);Reset(spRagdoll);part.BSTScatterTableBase_dtor_NiPointer_bhkPhysicsSystem();}
}   // namespace ns_ContactListenerData_dtor

// @f4 0x140f9f050
namespace ns_hkBitField_dtor {
struct hkBitField {
    void* m_storage_m_words_m_data;
    int32_t m_storage_m_words_m_size;
    int32_t m_storage_m_words_m_capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkBitField_dtor(hkBitField* array) {
    const int32_t capacityAndFlags = array->m_storage_m_words_m_capacityAndFlags;
    array->m_storage_m_words_m_size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->m_storage_m_words_m_data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->m_storage_m_words_m_data = nullptr;
    array->m_storage_m_words_m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkBitField_dtor

// @f4 0x140f9f0c0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_bhkPhysicsSystem_operator_assign_BSRagdollContactListenerModifierInterfac(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140f9f110  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_BSRagdollContactListenerModifier_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x140f9f1a0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpRagdoll_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x140f9f3c0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0290a2ce_operator_call {
uint64_t bhkPhysicsSystem_ContainsBodyId(uint64_t, uint32_t);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_0290a2ce_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint64_t callResult1 = bhkPhysicsSystem_ContainsBodyId(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(value7);
    return value8 == static_cast<uint8_t>(0);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0290a2ce_operator_call

// @f4 0x140f9f400
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_1760(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140f9f450
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_bhkPhysicsSystem {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSTScatterTableEntry
{
	NiRefObject* Item;
	unsigned __int64 pNext;
};


BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_bhkPhysicsSystem(BSTScatterTableEntry* apThis, unsigned int auiFlags)
{
	apThis->pNext = 0;
	if (NiRefObject* p0 = apThis->Item)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_bhkPhysicsSystem

// @f4 0x140f9f4c0
namespace ns_BSRagdollContactListenerModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern const void* const BSRagdollContactListenerModifierInterface_vftable[];
void BSIRagdollContactListenerModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSRagdollContactListenerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSRagdollContactListenerModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = nullptr;
    BSIRagdollContactListenerModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_scalar_deleting_dtor

// @f4 0x140f9f530
namespace ns_ContactListenerData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ContactListenerData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ContactListenerData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ContactListenerData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ContactListenerData_scalar_deleting_dtor

// @f4 0x140f9f590
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_bhkPhysicsSystem {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_bhkPhysicsSystem(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_bhkPhysicsSystem

// @f4 0x140f9f5f0  bscore/BSTArray.inl:616
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

extern const char BSTScatterTableKernel_deadbeef_NiPointer_bhkPhysicsSystem[];


struct LocalContactListenerData
{
    LocalContactListenerData() throw()
        : pName(BSTScatterTableKernel_deadbeef_NiPointer_bhkPhysicsSystem), f0c(0), f10(0), f14(0),
          d28(0), d30(0), d38(0), d50(0) {}

    char pad00[0xc];
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    const char* pName;               // 0x18
    char pad20[0x8];
    uint64_t d28;
    uint64_t d30;
    uint64_t d38;
    hkArray<void*> contacts;         // 0x40
    uint32_t d50;
};

struct ContactListenerArray : public BSTSmallArrayHeapAllocator<0x6e0>
{
    BSTArrayBase base;

    uint32_t BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add();
};

// src: PC_PDB_2019 0x140f9f5f0 (BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Add)
uint32_t ContactListenerArray::BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(LocalContactListenerData));
    if (index != 0xffffffff)
    {
        LocalContactListenerData* element = &((LocalContactListenerData*)GetData())[index];
        if (element)
            new (element) LocalContactListenerData();
    }
    return index;
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add

// @f4 0x140f9f6b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ContactListenerData {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x6e0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_ContactListenerData();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_ContactListenerData()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 88);
}
}   // namespace ns_BSTArray_AddUninitialized_ContactListenerData

// @f4 0x140f9f6f0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_bhkPhysicsSystem {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_bhkPhysicsSystem(Output* output, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->Entries[auiIndex], 8);
    output->pNode = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_bhkPhysicsSystem

// @f4 0x140f9f740  bscore/BSTArray.h:838
struct Obj {
    char m_pad_0x0[0x8];
    void* pAllocator;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->pAllocator, b, c, 1760); }

// @f4 0x140f9f750  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkPhysicsSystem {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkPhysicsSystem(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkPhysicsSystem

// @f4 0x140f9f7f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Clear {
extern "C" {
void ContactListenerData_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x58];
    ~Elem() { ContactListenerData_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x6e0];
    };
    uint32_t iSize;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool abFreeMemory) {
    if (Data()) {
        uint32_t n = iSize;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Clear

// @f4 0x140f9f880  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_bhkPhysicsSystem {
struct TreePage
{
    uint64_t Entries[6];
    TreePage* nextFree;
};

struct PageReleasePolicy {};
struct BSTBTreePolicy;

void BSTBTreePolicy_ClearNode_bhkPhysicsSystem(BSTBTreePolicy* tree, TreePage** root, const PageReleasePolicy* policy,
                   bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* tree, TreePage* page);

struct BSTBTreePolicy
{
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    TreePage* pRoot;
    TreePage* pAvailNodes;

    void BSTBTreePolicy_ClearImpl_bhkPhysicsSystem(bool abFreeMemory);
};

void BSTBTreePolicy::BSTBTreePolicy_ClearImpl_bhkPhysicsSystem(bool abFreeMemory)
{
    PageReleasePolicy policy;
    BSTBTreePolicy_ClearNode_bhkPhysicsSystem(this, &pRoot, &policy, abFreeMemory);
    if (abFreeMemory)
    {
        TreePage* page = pAvailNodes;
        if (page)
        {
            do
            {
                TreePage* released = page;
                page = page->nextFree;
                BSTObjectArenaScrapAlloc_Deallocate(this, released);
            } while (page);
        }
    }
    uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_bhkPhysicsSystem

// @f4 0x140f9f970  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* pAllocator;
};

void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(pAllocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate

// @f4 0x140f9f980  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkPhysicsSystem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkPhysicsSystem(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkPhysicsSystem

// @f4 0x140f9f9d0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_bhkPhysicsSystem {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_bhkPhysicsSystem(layout::BSTBTreePolicy_bhkPhysicsSystem* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_bhkPhysicsSystem* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_bhkPhysicsSystem

// @f4 0x140f9fa40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ContactListenerData {
namespace {
    struct ContactListenerData;
}
extern void ContactListenerData_dtor(ContactListenerData* element);

namespace {
    struct ContactListenerData {
        unsigned char storage[88];
        ~ContactListenerData() { ContactListenerData_dtor(this); }
    };
}

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140f9fa40
void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    ContactListenerData* elements = static_cast<ContactListenerData*>(GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        elements[i].~ContactListenerData();
}
}   // namespace ns_BSTArray_DestructItems_ContactListenerData

// @f4 0x140f9fb10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTSetKeyValuePolicy {
struct Resource;

struct NiPointer_bhkPhysicsSystem {
    Resource* m_pObject;
};

struct ResourceEntry {
    NiPointer_bhkPhysicsSystem Item;
    ResourceEntry* pNext;
};

struct ResourceSet {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* chainEnd;
    void* allocator;
    ResourceEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const Resource* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_bhkPhysicsSystem_BSTSetKeyValuePolicy(const ResourceSet*, ResourceEntry*, uint32_t hash,
    const NiPointer_bhkPhysicsSystem& key, NiPointer_bhkPhysicsSystem& result);

bool BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTSetKeyValuePolicy(const ResourceSet* set, const NiPointer_bhkPhysicsSystem& aKey, NiPointer_bhkPhysicsSystem& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey.m_pObject, 0);
    return BSTScatterTableKernel_GetAt_bhkPhysicsSystem_BSTSetKeyValuePolicy(set, set->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTSetKeyValuePolicy

// @f4 0x140f9fc50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_bhkPhysicsSystem {
struct BSTScatterTableEntry
{
    uint64_t Item;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_bhkPhysicsSystem(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_bhkPhysicsSystem

// @f4 0x140f9fca0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_bhkPhysicsSystem {
// BSTScatterTableKernel_GetOccupied_bhkPhysicsSystem: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Item;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_bhkPhysicsSystem(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_bhkPhysicsSystem

// @f4 0x140f9fcc0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_bhkPhysicsSystem_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_NiPointer_bhkPhysicsSystem_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_bhkPhysicsSystem_Hash

// @f4 0x140f9fd50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSRagdollContactListenerModifierInterface {
class BSRagdollContactListenerModifierInterface {
public:
    virtual void Destroy(bool releaseStorage);
};
extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSRagdollContactListenerModifierInterface() {
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSRagdollContactListenerModifierInterface

// @f4 0x140f9fd80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSRagdollContactListenerModifierInterface {

extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>
struct BSRagdollContactListenerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSRagdollContactListenerModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface_global->~BSRagdollContactListenerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSRagdollContactListenerModifierInterface

// @f4 0x140f9fdb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_MoveItems {
struct Anonymous_namespace_ContactListenerData;  // `anonymous_namespace'::ContactListenerData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<`anonymous_namespace'::ContactListenerData, BSTSmallArrayHeapAllocator<1760>>
struct Anonymous_namespace_ContactListenerDataArraySmall1760 : BSTSmallArrayHeapAllocator<1760>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ContactListenerDataArraySmall1760::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(GetData(), aiDestIndex, aiSrcIndex, aiCount, 88  /* sizeof(`anonymous_namespace'::ContactListenerData) */);
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_MoveItems

// @f4 0x140f9fdf0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_bhkPhysicsSystem {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_bhkPhysicsSystem(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_bhkPhysicsSystem

// @f4 0x140f9fe70  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_bhkPhysicsSystem {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_bhkPhysicsSystem(layout::BSTBTreePolicy_bhkPhysicsSystem* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_bhkPhysicsSystem

// @f4 0x140f9fec0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem()
{
}

// @f4 0x140f9fed0  bscore/BSTSmallArray.inl:28
unsigned int BSTSmallArrayHeapAllocator_1760_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}

// @f4 0x140f9fee0  bscore/BSTSmallArray.inl:68
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
};

void* BSTSmallArrayHeapAllocator_1760_QBuffer(TaggedPointer* object)
{
    if ((object->flags & 0x80000000u) != 0)
        return &object->value;
    return object->value;
}

// @f4 0x140f9ff00  bscore/BSTScatterTable.h:77
// Hands the object back unchanged; used where a predicate wants the pointer.
void* BSTScatterTableEntry_QKey_bhkPhysicsSystem(void* apObject)
{
    return apObject;
}

// @f4 0x140f9ff10  bscore/bstset.h:32
void* BSTSetKeyValuePolicy_QKey_bhkPhysicsSystem(void* value)
{
    return value;
}

// @f4 0x140f9ff20  bscore/bstscrapset.h:41
void* BSTScrapSet_Entry_QKey_bhkPhysicsSystem(void* value)
{
    return value;
}

// @f4 0x140f9ff30  bscore/bstbtree.h:180
// BSTBTreePolicy_Node_QLeftEntryNode_bhkPhysicsSystem: indexed qword field getter, table at 0x30.
// src: reasoned â€” unsigned index keeps the zero-extend + scaled load (L37).
long long BSTBTreePolicy_Node_QLeftEntryNode_bhkPhysicsSystem(void* self, unsigned int index) {
    return *(long long*)((char*)self + 0x30 + (size_t)index * 8);
}

// @f4 0x140f9ff40  bscore/bstbtree.h:184
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28;
    void* value;
};

// src: reasoned — returns the element after the one indexed
void* BSTBTreePolicy_Node_QRightEntryNode_bhkPhysicsSystem(Self* self, unsigned int index)
{
    return (&self->value)[index + 1];
}

// @f4 0x140f9ff50  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_bhkPhysicsSystem {
extern char BSTScatterTableKernel_deadbeef_NiPointer_bhkPhysicsSystem;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_bhkPhysicsSystem() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_bhkPhysicsSystem() const
{
    return &BSTScatterTableKernel_deadbeef_NiPointer_bhkPhysicsSystem;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_bhkPhysicsSystem

// @f4 0x140f9ff60  bscore/BSTScatterTable.h:78
void* BSTScatterTableEntry_QValue_bhkPhysicsSystem(void* value)
{
    return value;
}

// @f4 0x140f9ff70  bscore/bstset.h:33
void* BSTSetKeyValuePolicy_QValue_bhkPhysicsSystem(void* value)
{
    return value;
}

// @f4 0x140f9ff80  bscore/bstscrapset.h:43
void* BSTScrapSet_Entry_QValue_bhkPhysicsSystem(void* value)
{
    return value;
}

// @f4 0x140f9ff90  bscore/BSTArray.h:844
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6E0>>::Reallocate (vtable slot 1).  src: RTTI
// The shared template cannot take a member named BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate, so this stand-in repeats its layout.
// BSTSmallArrayHeapAllocatorCore_Reallocate: the small-array allocator's Reallocate, given the size of its inline buffer last.
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);

struct BSTSmallArrayAllocatorFunctor6E0
{
    bool BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    void* vtable;     // +00
    void* pAllocator;  // +08
};

bool BSTSmallArrayAllocatorFunctor6E0::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(pAllocator, minCount, frontCount, shiftCount, backCount, itemSize, 0x6E0);
}

// @f4 0x140f9fff0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Item;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_NiPointer_bhkPhysicsSystem(Table_BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem(Table_BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_NiPointer_bhkPhysicsSystem(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem

// @f4 0x140fa0120  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove {
struct Elem {
    uint8_t unk00[0x58];
};

struct SmallArr {
    uint32_t capacity;
    uint32_t unk04;
    union {
        Elem* heap;
        Elem local[20];
    };
    BSTArrayBase base;
};

extern void ContactListenerData_dtor(Elem* elem);

void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove(SmallArr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        uint32_t isLocal = arr->capacity >> 31;
        Elem* d = isLocal ? arr->local : arr->heap;
        if (d) {
            Elem* p = isLocal ? arr->local : arr->heap;
            if (size) {
                size_t i = size;
                do {
                    ContactListenerData_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        Elem* p = d + aiIndex;
        if (aiHowMany) {
            size_t i = aiHowMany;
            do {
                ContactListenerData_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
        Elem* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        arr->base.MoveItems(d2, aiIndex, aiIndex + aiHowMany, moveCount, sizeof(Elem));
        arr->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove

// @f4 0x140fa0370  bscore/BSTArray.inl:1146
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast_uint {
// One 0x58-byte element.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t SystemSet_pTerminator;
    uint64_t unk20;
    uint64_t SystemSet_pTable;
    uint64_t spRagdoll;
    uint64_t spModifier;
    uint64_t ManifoldProcessedFlagSet_m_storage_m_words_m_data;
    uint64_t unk48;
    uint64_t unk50;
};

// Storage for up to 20 entries in place, or a heap block.
struct EntryAllocator
{
    uint32_t capacity;          // bit 31 set while the inline storage is used
    uint32_t unk04;
    union
    {
        Entry inlineItems[20];
        Entry* heapItems;
    };

    // The entries' storage: the inline block or the heap block.
    Entry* GetItems()
    {
        if (capacity & 0x80000000)
            return inlineItems;
        return heapItems;
    }
};

// The array: its storage, then the shared array header with the size at 0x6e8.
struct EntryArray : EntryAllocator, BSTArrayBase
{
};

void ContactListenerData_dtor(Entry* entry);

// Removes count entries starting at index: releases each one, then moves the tail down over them.
void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast(EntryArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = array->size - aiIndex - aiHowMany;
    uint32_t moved = tail < aiHowMany ? tail : aiHowMany;
    Entry* item = array->GetItems() + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i)
    {
        ContactListenerData_dtor(item);
        ++item;
    }
    uint32_t source = array->size - moved;
    array->MoveItems(array->GetItems(), aiIndex, source, moved, sizeof(Entry));
    array->size -= aiHowMany;
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast_uint

// @f4 0x140fa0450  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_bhkPhysicsSystem {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_NiPointer_bhkPhysicsSystem(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_bhkPhysicsSystem

// @f4 0x140fa0600  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy_EntryAccum {
    uint64_t Entry;
    BSTBTreePolicy_Node* pNode;
    BSTBTreePolicy_EntryAccum() : pNode(0) {}
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint8_t* rHandler;
    uint32_t uiUniqueKey;
    BSTBTreePolicy_PreviousValueInvokedDetect(uint8_t* where) : rHandler(where), uiUniqueKey(1) {}
};

struct BSTBTreePolicy;
void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_PreviousValueInvokedDetect(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, uint32_t& splitNeeded,
                   BSTBTreePolicy_EntryAccum& split, const uint64_t& key, const uint64_t& value,
                   BSTBTreePolicy_PreviousValueInvokedDetect& position, bool replace);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    BSTBTreePolicy_Node* AllocNode() {
        BSTBTreePolicy_Node* node = pAvailNodes;
        if (node) {
            pAvailNodes = node->pNodes[0];
        } else {
            node = (BSTBTreePolicy_Node*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            uiAllocatedSize += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet(BSTBTreePolicy* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->pRoot == 0) {
        BSTBTreePolicy_Node* first = tree->AllocNode();
        first->uiUsedEntries = 0;
        tree->pRoot = first;
        first->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* oldRoot = tree->pRoot;
    BSTBTreePolicy_EntryAccum split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    BSTBTreePolicy_PreviousValueInvokedDetect position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_bhkPhysicsSystem_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        BSTBTreePolicy_Node* newRoot = tree->AllocNode();
        newRoot->uiUsedEntries = 1;
        newRoot->pNodes[0] = oldRoot;
        newRoot->Entries[0] = split.Entry;
        newRoot->pNodes[1] = split.pNode;
        tree->pRoot = newRoot;
    }
    tree->uiActiveEntry += position.uiUniqueKey;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_BSTScrapSet

// @f4 0x140fa0720  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList_2 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct BSTScatterTableBase
{
	unsigned int m_unk00;                  // 00
	unsigned int uiSize;               // 04
	unsigned int uiFree;                   // 08
	unsigned int uiLastFree;                   // 0C
	ScatterEntry* pTerminator;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* pTable;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList_2(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool BSTScatterTableBase::BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList_2(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_NiPointer(pTable, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_NiPointer_bhkPhysicsSystem();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_BSTSetKeyValuePolicy_BSRagdollContactList_2

// @f4 0x140fa0820  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_bhkPhysicsSystem {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_bhkPhysicsSystem(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_bhkPhysicsSystem

// @f4 0x140fa0890  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_unsigned_int_reserve {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<uint32_t>::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int cap2 = capacity * 2;
        int newCapacity = n < cap2 ? cap2 : n;
        return hkArrayUtil::hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(uint32_t));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_unsigned_int_reserve

// @f4 0x140fa08f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_unsigned_int_setSize_BSRagdollContactListenerModifierInterfac {
// src: Havok (hkArrayBase<T>::_setSize for a 4-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.



struct Element
{
    char data[0x4];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_unsigned_int_setSize_BSRagdollContactListenerModifierInterfac

// @f4 0x140fa0970  Havok/common/base/container/bitfield/hkBitField.inl:96
namespace ns_hkBitFieldBase_assignRange {
typedef uint32_t hkUint32;


template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}


template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x140fa0970
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 c = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (c & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (c & endMask);
        hkString::memSet4(&words[startWord + 1], c, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (c & mask);
    }
}

template void hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace ns_hkBitFieldBase_assignRange

// @f4 0x140fa0bf0  Havok/common/base/container/string/hkString.inl:210
// Reasoned: fills count 32-bit values.
void hkString_memSet4(uint32_t* dst, uint32_t value, int32_t numWords)
{
    for (int32_t i = numWords - 1; i >= 0; --i)
        *dst++ = value;
}

// @f4 0x140fa0c10  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_reserve {
struct hkArray_unsigned_int {
    char pad00[0xc];
    uint32_t m_capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, hkArray_unsigned_int* self, int newCapacity, int mode);

uint32_t* hkArray_unsigned_int_hkContainerHeapAllocator_reserve(hkArray_unsigned_int* self, uint32_t* result, int size)
{
    int capacity = self->m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int grown = capacity * 2;
        if (size < grown)
            size = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, size, 4);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_reserve

// @f4 0x140fa0c70  Havok/common/base/container/bitfield/hkBitField.inl:596
namespace ns_hkBitFieldBase_resize {
typedef int32_t hkResult;

// Reserves room in a Havok array and reports success through result.
// src: reasoned name
extern "C" hkResult* hkArrayUtil_reserve(hkResult* result, void* allocator, void* array, int numElem, int elemSize);

// The engine's default array allocator.  src: reasoned name
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// A bit set: a word array plus the bit count it currently represents.
// src: reasoned name
struct hkBitFieldBase
{
    uint32_t* m_storage_m_words_m_data;             // 0x00
    int32_t m_storage_m_words_m_size;                // 0x08
    uint32_t m_storage_m_words_m_capacityAndFlags;  // 0x0c
    int32_t m_storage_m_numBits;            // 0x10
};

// src: reasoned name — sets the bit count and grows the word array to fit.
void hkBitFieldBase_resize(hkBitFieldBase* self, void* startBit, int32_t numBits)
{
    int32_t& count = self->m_storage_m_numBits;
    count = numBits;

    int32_t words = (numBits + 31) >> 5;
    int32_t capacity = (int32_t)(self->m_storage_m_words_m_capacityAndFlags & 0x3fffffff);

    if (capacity < words)
    {
        int32_t grow = words;
        int32_t doubled = capacity + capacity;
        if (grow < doubled)
            grow = doubled;

        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, self, grow, 4);
    }

    self->m_storage_m_words_m_size = words;
}
}   // namespace ns_hkBitFieldBase_resize

// @f4 0x140fa0ce0  Havok/common/base/container/bitfield/hkBitField.h:88
namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_resize {
// src: Havok (hkBitField: hkArray<hkUint32> words plus the bit count): resizes to numBits bits, keeping one 32-bit
// word per 32 bits (hkArray::setSize through hkArrayUtil::_reserve with the container allocator when it must grow).
// The first argument is not used.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc


// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct hkArray_unsigned_int
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(uint32_t));
        }
        m_size = n;
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator
{
public:
    void resize(int unused, int numBits);

    hkArray_unsigned_int m_words;   // 00
    int m_numBits;                // 10
};

void hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator::resize(int startBit, int numBits)
{
    m_numBits = numBits;
    m_words.setSize((numBits + 31) >> 5);
}
}   // namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_resize

// @f4 0x140fa0d50  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_setSize_BSRagdollContactListenerModifierInterfac {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint32_t, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = getCapacity();
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint32_t));
    }
    m_size = size;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_setSize_BSRagdollContactListenerModifierInterfac

// @f4 0x140fa0f10  Havok/common/base/container/bitfield/hkBitField.inl:655
namespace ns_hkBitFieldBase_trySetSize {
// src: Havok (hkBitField::setSizeAndFill shape: hkArray<hkUint32> words plus the bit count). Reserves one 32-bit
// word per 32 bits (hkArrayUtil::_reserve with the container allocator); on failure returns HK_FAILURE, otherwise
// resizes and fills the bits (hkBitFieldBase_setSizeAndFill) and returns HK_SUCCESS.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    bool operator!=(int value) const { return m_enum != value; }

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct hkArray_unsigned_int
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            return hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(uint32_t));
        }
        return hkResult(0);
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitFieldBase
{
public:
    hkResult setSizeAndFill(int startBit, int numBits, int fillValue);
    void hkBitFieldBase_setSizeAndFill(int startBit, int numBits, int fillValue);

    hkArray_unsigned_int m_words;   // 00
    int m_numBits;                // 10
};

hkResult hkBitFieldBase::setSizeAndFill(int startBit, int numBits, int fillValue)
{
    hkResult reserveRes = m_words.reserve((numBits + 31) >> 5);
    if (reserveRes != 0)
        return hkResult(1);
    hkBitFieldBase_setSizeAndFill(startBit, numBits, fillValue);
    return hkResult(0);
}
}   // namespace ns_hkBitFieldBase_trySetSize

// @f4 0x142ab41e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab41f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab4200  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:54
namespace ns_init_ContactListenerDataA {
struct GlobalObject;
extern GlobalObject ContactListenerDataA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_ContactListenerDataA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ContactListenerDataA()
{
    BSTArrayBase_ctor(&ContactListenerDataA_iSize);
    return atexit_atonexit(atexit_ContactListenerDataA);
}
}   // namespace ns_init_ContactListenerDataA

// @f4 0x142ab4220  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac, 0);
}

// @f4 0x142ab4230  game/ai/animation/BSRagdollContactListenerModifierInterface.cpp:36
extern uint32_t QueueLock_uiLockCount;

void init_QueueLock()
{
    QueueLock_uiLockCount = 0;
}

// @f4 0x142ab4240  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
extern float fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac()
{
    fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac = 1.0f / fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
}

// @f4 0x142ab4260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac {
extern float fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vBS2HkScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac;
extern float vBS2HkScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac()
{
    vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac = fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
    vBS2HkScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac = fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
    vBS2HkScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac = fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab4290  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac {
extern float fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vHk2BSScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac;
extern float vHk2BSScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac()
{
    vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac = fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
    vHk2BSScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac = fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
    vHk2BSScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac = fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac

// @f4 0x142be80a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSRagdollContactListenerModifierInterfac

// @f4 0x142be80b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSRagdollContactListenerModifierInterfac

// @f4 0x142be80c0
namespace ns_atexit_ContactListenerDataA {
struct ContactListenerData {
    uint8_t unk00[0x58];
};

struct ContactListenerDataA {
    uint32_t flag;
    uint8_t unk04[4];
    ContactListenerData* data;
};

struct BSTArrayBase {
    uint32_t iSize;
};

extern ContactListenerDataA ContactListenerDataA_2;
extern BSTArrayBase ContactListenerDataA_iSize;

void ContactListenerData_dtor(ContactListenerData* entry);
extern "C" void* BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

// src: PC_PDB_2019 0x142be80c0
__forceinline void Help_1(uint32_t flagBits, ContactListenerData*& current, ContactListenerData* data, uint32_t count)
{
    if (flagBits == 0)
        current = data;

    if (count != 0)
    {
        int64_t remaining = count;
        do
        {
            ContactListenerData_dtor(current);
            ++current;
        } while (--remaining != 0);
    }

    BSTSmallArrayHeapAllocatorCore_Deallocate(&ContactListenerDataA_2);
    ContactListenerDataA_iSize.iSize = 0;
}

void atexit_ContactListenerDataA()
{
    uint32_t flagBits = (&ContactListenerDataA_2.flag)[0] >> 31;
    ContactListenerData* data = ContactListenerDataA_2.data;

    if (flagBits != 0 || data != 0)
    {
        ContactListenerData* current = (ContactListenerData *)(&ContactListenerDataA_2.data);
        Help_1(flagBits, current, data, ((&ContactListenerDataA_iSize.iSize)[0]));
    }
    BSTArrayBase_dtor(&ContactListenerDataA_iSize);
}
}   // namespace ns_atexit_ContactListenerDataA
