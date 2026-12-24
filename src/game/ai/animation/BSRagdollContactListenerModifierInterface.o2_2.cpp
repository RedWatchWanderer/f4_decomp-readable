// Functions of game/ai/animation/BSRagdollContactListenerModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f9bc80
namespace ns_BSRagdollContactListenerModifierInterface_ctor {
class BSRagdollContactListenerModifierInterface;

extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_68;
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
    BSTSingletonSDMBase_pinstanceS_68 = static_cast<BSRagdollContactListenerModifierInterface*>(this);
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

// @f4 0x140f9bd00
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

extern BSTSmallArray<ContactListenerData, 20> ContactListenerDataA_2;   // ContactListenerDataA

// src: PC_PDB_2019 (BSIRagdollContactListenerModifierSingleton)
class BSIRagdollContactListenerModifierSingleton
{
public:
    virtual ~BSIRagdollContactListenerModifierSingleton();
};

extern BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_pInstanceS;   // the registered modifier

class BSRagdollContactListenerModifierInterface;
extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_68;      // pinstanceS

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
    if (BSTSingletonSDMBase_pinstanceS_68) {
        BSTSingletonSDMBase_pinstanceS_68->~BSRagdollContactListenerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_68 = 0;
    }
    ContactListenerDataA_2.Clear(true);
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_KillSDM

// @f4 0x140f9bdb0
namespace ns_BSRagdollContactListenerModifierInterface_ProcessQueue {
// Does nothing (an empty override or callback).
void BSRagdollContactListenerModifierInterface_ProcessQueue()
{
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_ProcessQueue

// @f4 0x140f9bdc0
namespace ns_BSRagdollContactListenerModifierInterface_ReleaseRagdoll {
// Types the shared headers do not carry yet.  src: PC_PDB_2019 (class names and layouts).

class NiAVObject;
class bhkPhysicsSystem;

// The arena the ragdoll set's nodes come from.  src: PC_PDB_2019
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* m_pScrap;
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apBlock) const;
};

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
    BSTScrapSet() : m_uiSize(0), m_uiUnits(6), m_pRoot(0), m_pNodes(0) {
        RagdollSetNode* pNewNode = static_cast<RagdollSetNode*>(m_alloc.Allocate(sizeof(RagdollSetNode)));
        pNewNode->m_uiEntryCount = 0;
        pNewNode->m_apEntry[0] = 0;
        m_pRoot = pNewNode;
    }

    bool Contains(bhkPhysicsSystem* apSystem) const;
    void Add(bhkPhysicsSystem* apSystem);

    BSTObjectArenaScrapAlloc m_alloc;
    unsigned int m_uiSize;
    unsigned int m_uiUnits;
    RagdollSetNode* m_pRoot;
    RagdollSetNode* m_pNodes;
};

// One registered contact listener.  src: PC_PDB_2019 (element stride 0x58)
struct ContactListenerData {
    bhkPhysicsSystem* pPhysicsSystem;
    NiAVObject* pObject;
};

// Helpers of this translation unit that the shared map does not bind yet.
bool BSVisit_TraverseScenegraphNPCollision_lambda_79390127(NiAVObject* apObject, void* apFunctor);
bool BSTArray_ConditionalRemove_lambda_fc862017_bool(void* apArray, void* apPredicate, bool abMoveUp);
void BSTBTreePolicy_dtor_BSRagdollContactListenerModifierInterfac(void* apSet);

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

extern char ContactListenerDataA_2;
extern BSSpinLock QueueLock_2;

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
        QueueLock_2.Lock();
        RemoveReleasedListener removeListener;
        removeListener.pReleased = &releasedRagdoll;
        removeListener.pSet = &physicsSystemSet;
        removeListener.pObject = ap3d;
        BSTArray_ConditionalRemove_lambda_fc862017_bool(&ContactListenerDataA_2, &removeListener, false);
        bReleasedRagdoll = releasedRagdoll;
        QueueLock_2.Unlock();
    }

    BSTBTreePolicy_dtor_BSRagdollContactListenerModifierInterfac(&physicsSystemSet);
    return bReleasedRagdoll;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_ReleaseRagdoll
