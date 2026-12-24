// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141d83830
namespace ns_bhkPhysicsSystem_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class bhkPhysicsSystemBase;
void NiObject_ctor(bhkPhysicsSystemBase* system);

class __declspec(novtable) bhkPhysicsSystemBase {
public:
    __forceinline bhkPhysicsSystemBase() {
        NiObject_ctor(this);
    }
    virtual ~bhkPhysicsSystemBase();

    uint64_t unk08;
};

class bhkPhysicsSystem : public bhkPhysicsSystemBase {
public:
    __forceinline bhkPhysicsSystem() {}
    virtual ~bhkPhysicsSystem();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    struct State {
        __forceinline State() : unk10(0), unk18(0), unk20(false) {}

        uint64_t unk10;
        uint64_t unk18;
        bool unk20;
    } state;
};

// Allocates a new physics system.
bhkPhysicsSystem* bhkPhysicsSystem_CreateObject() {
    return new bhkPhysicsSystem();
}
}   // namespace ns_bhkPhysicsSystem_CreateObject

// @f4 0x141d838b0
namespace ns_bhkPhysicsSystem_CreateClone {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        const unsigned __int64 uiKeyBits = reinterpret_cast<unsigned __int64>(akKey);
        BSCRC32::GenerateCRC(uiHash, uiKeyBits, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
protected:
    NiObject();

public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class hknpPhysicsSystemData : public hkReferencedObject {
};
class hknpPhysicsSystem : public hkReferencedObject {
};

// src: PC_PDB_2019 (class and member names)
class bhkPhysicsSystem : public NiObject {
public:
    bhkPhysicsSystem() : ActivateOnAdd(false) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }

    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d838b0
NiObject* bhkPhysicsSystem::CreateClone(NiCloningProcess& arCloning)
{
    ScopedMemoryContext kContext(0x32);
    NiObject* pkClone = nullptr;
    arCloning.m_kCloneMap.GetAt(this, pkClone);
    if (pkClone) {
        return pkClone;
    }
    bhkPhysicsSystem* pkNew = new bhkPhysicsSystem;
    CopyMembers(pkNew, arCloning);
    return pkNew;
}
}   // namespace ns_bhkPhysicsSystem_CreateClone

// @f4 0x141d84cc0
namespace ns_bhkPhysicsSystem_RemoveSubSystemFromWorld {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool operator==(const hknpBodyId& arOther) const
    {
        return m_serialAndIndex == arOther.m_serialAndIndex;
    }
};

struct hknpConstraintIdDiscriminant
{
};

typedef hkHandle<unsigned int, 0x7FFFFFFFu, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpActivationMode
{
    enum Enum
    {
        DONT_ACTIVATE = 0,
        ACTIVATE = 1
    };
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;

        explicit ReadAccess(hknpThreadSafetyCheck& arCheck) : m_check(arCheck)
        {
            m_check.acquireReadAccess();
        }

        ~ReadAccess()
        {
            m_check.releaseReadAccess();
        }
    };

    uint8_t aState[0x10];
};

struct hknpConstraint
{
    enum Flags
    {
        FLAG_IS_DISABLED = 0x04
    };

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    uint8_t aConstraintMid[0x0E];
    uint8_t m_flags;
    uint8_t aConstraintTail[0x21];
};

class hknpWorld
{
public:
    void disableConstraint(hknpConstraintId aId);
    void removeBodies(const hknpBodyId* apBodyIds, int aiNumBodies, hknpActivationMode::Enum aeMode);

    uint8_t aWorldHeader[0x128];
    hknpConstraint* m_constraints;
    uint8_t aWorldMid[0x560];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpPhysicsSystemData;

class hknpPhysicsSystem
{
public:
    uint8_t aSystemHeader[0x18];
    hknpWorld* getWorld() const { return m_world; }
    hknpWorld* m_world;
    uint8_t aSystemMid[0x10];
    hkArray<hknpConstraintId, hkContainerHeapAllocator> m_constraints;
};

class bhkPhysicsSystem : public NiObject
{
public:
    virtual bool RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId>& arBodyIdA);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d84cc0
bool bhkPhysicsSystem::RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId>& arBodyIdA)
{
    if (!spSystemInstance || arBodyIdA.getSize() == 0)
    {
        return false;
    }

    for (int i = 0; i < spSystemInstance->m_constraints.getSize(); ++i)
    {
        const hknpConstraint* pConstraintA;
        {
            hknpWorld* pWorld = spSystemInstance->getWorld();
            hknpConstraintId kId = spSystemInstance->m_constraints[i];
            hknpThreadSafetyCheck::ReadAccess kOuter(pWorld->m_threadSafetyCheck);
            {
                hknpThreadSafetyCheck::ReadAccess kInner(pWorld->m_threadSafetyCheck);
            }
            pConstraintA = &pWorld->m_constraints[kId.value()];
        }
        int iIndex = arBodyIdA.indexOf(pConstraintA->m_bodyIdA);
        if (iIndex == -1)
        {
            hknpWorld* pWorld = spSystemInstance->getWorld();
            hknpConstraintId kId = spSystemInstance->m_constraints[i];
            const hknpConstraint* pConstraint;
            {
                hknpThreadSafetyCheck::ReadAccess kOuter(pWorld->m_threadSafetyCheck);
                {
                    hknpThreadSafetyCheck::ReadAccess kInner(pWorld->m_threadSafetyCheck);
                }
                pConstraint = &pWorld->m_constraints[kId.value()];
            }
            iIndex = arBodyIdA.indexOf(pConstraint->m_bodyIdB);
        }
        if (iIndex != -1)
        {
            bool bEnabled;
            {
                hknpWorld* pWorld = spSystemInstance->getWorld();
                hknpConstraintId kId = spSystemInstance->m_constraints[i];
                hknpThreadSafetyCheck::ReadAccess kAccess(pWorld->m_threadSafetyCheck);
                const hknpConstraint* pConstraint;
                {
                    hknpThreadSafetyCheck::ReadAccess kOuter(pWorld->m_threadSafetyCheck);
                    {
                        hknpThreadSafetyCheck::ReadAccess kInner(pWorld->m_threadSafetyCheck);
                    }
                    pConstraint = &pWorld->m_constraints[kId.value()];
                }
                bEnabled = (pConstraint->m_flags & hknpConstraint::FLAG_IS_DISABLED) == 0;
            }
            if (bEnabled)
            {
                spSystemInstance->getWorld()->disableConstraint(spSystemInstance->m_constraints[i]);
            }
        }
    }

    spSystemInstance->getWorld()->removeBodies(arBodyIdA.begin(), arBodyIdA.getSize(), hknpActivationMode::ACTIVATE);
    return true;
}
}   // namespace ns_bhkPhysicsSystem_RemoveSubSystemFromWorld
