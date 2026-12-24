// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>
#include "NiObject.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/hknpConstraintIdDiscriminant.h"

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
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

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

// @f4 0x141d84090
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkPhysicsSystem_CreateUniqueSystem {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(uint32_t auiReserve) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, auiReserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  uint32_t QSize() const { return size; }
  T &operator[](uint32_t auiIndex) { return static_cast<T *>(data)[auiIndex]; }
  const T &operator[](uint32_t auiIndex) const { return static_cast<const T *>(data)[auiIndex]; }
  int GetItemIndex(const T &arItem, uint32_t auiStartIndex = 0) const {
    int iIndex = -1;
    const uint32_t uiSize = size;
    for (uint32_t i = auiStartIndex; i < uiSize && iIndex == -1; ++i) {
      if ((*this)[i] == arItem)
        iIndex = i;
    }
    return iIndex;
  }
  void AddUnique(const T &arItem) {
    if (GetItemIndex(arItem) == -1)
      Add(arItem);
  }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      uiIndex = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff)
      new (&static_cast<T *>(data)[uiIndex]) T(arItem);
    return uiIndex;
  }
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  hknpBodyId() {}
  explicit hknpBodyId(int id) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(id) {}
};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int id)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>(id) {}
};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int id) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(id) {}
};
struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {
  enum Preset { STATIC, DYNAMIC, KEYFRAMED, FROZEN, DEBRIS };
  hknpMotionPropertiesId() {}
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdDiscriminant>(id) {}
};

class hkLocalFrame : public hkReferencedObject {};
class hknpShape : public hkReferencedObject {};
class hkpConstraintData;

struct hknpBodyCinfo {
  hknpBodyCinfo();
  hknpBodyCinfo &operator=(const hknpBodyCinfo &);
  const hknpShape *m_shape;
  hknpBodyId m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkUint32 m_flags;
  hkReal m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkUint8 m_spuFlags;
  hkRefPtr<hkLocalFrame> m_localFrame;
};

struct hknpMotionCinfo {
  hknpMotionCinfo();
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  hkReal m_inverseMass;
  hkReal m_massFactor;
  hkReal m_maxLinearAccelerationDistancePerStep;
  hkReal m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal;
  hkVector4f m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity;
  hkVector4f m_angularVelocity;
};

class __declspec(align(16)) hknpMotionProperties {
public:
  hknpMotionProperties() : m_isExclusive(0) { setPreset(hknpMotionPropertiesId::DYNAMIC); }
  void setPreset(hknpMotionPropertiesId::Preset preset, float gravityHint = 9.81f,
                 float unitScaleHint = 1.0f);
  hkUint32 m_isExclusive;
  hkUint32 m_flags;
  hkReal m_gravityFactor;
  hkReal m_timeFactor;
  hkReal m_maxLinearSpeed;
  hkReal m_maxAngularSpeed;
  char m_deactivationState[0x40 - 24];
};

class __declspec(align(16)) hknpMaterial {
public:
  hknpMaterial();
  hknpMaterial &operator=(const hknpMaterial &);
  char m_materialState[0x50];
};

class hknpConstraintCinfo {
public:
  hknpConstraintCinfo() : m_constraintData(0), m_flags(0) {}
  hknpConstraintCinfo &operator=(const hknpConstraintCinfo &);
  hkpConstraintData *m_constraintData;
  hknpBodyId m_bodyA;
  hknpBodyId m_bodyB;
  hkUint8 m_flags;
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();
  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<hknpConstraintCinfo> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  hkStringPtr m_name;
};
class hknpPhysicsSystem : public hkReferencedObject {};

class NiObject : public NiRefObject {
public:
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

protected:
  NiObject();
};

class bhkPhysicsSystem : public NiObject {
public:
  bhkPhysicsSystem(hknpPhysicsSystemData &arData) : spSystemData(&arData), ActivateOnAdd(false) {}
  virtual ~bhkPhysicsSystem();
  virtual bhkPhysicsSystem *CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA);

  hkRefPtr<hknpPhysicsSystemData> spSystemData;
  hkRefPtr<hknpPhysicsSystem> spSystemInstance;
  bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d84090
bhkPhysicsSystem *
bhkPhysicsSystem::CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA) {
  bhkPhysicsSystem *psystem = 0;
  if (arBodyIdxA.QSize() != 0) {

    hknpPhysicsSystemData *pdata = new hknpPhysicsSystemData();
    hkArray<hknpBodyCinfo> &bodies = pdata->m_bodyCinfos;
    bodies.setSize(arBodyIdxA.QSize());
    for (uint32_t i = 0; i < arBodyIdxA.QSize(); ++i)
      bodies[i] = spSystemData->m_bodyCinfos[arBodyIdxA[i]];

    {
      BSScrapArray<hknpMotionId> oldMotionIdA(pdata->m_bodyCinfos.getSize());
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        if (pdata->m_bodyCinfos[i].m_motionId.isValid())
          oldMotionIdA.AddUnique(pdata->m_bodyCinfos[i].m_motionId);
      }
      for (uint32_t i = 0; i < oldMotionIdA.QSize(); ++i) {
        hknpMotionCinfo &motion = pdata->m_motionCinfos.expandOne();
        motion = spSystemData->m_motionCinfos[oldMotionIdA[i].value()];
      }
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        hknpBodyCinfo &body = pdata->m_bodyCinfos[i];
        hknpMotionId newId(oldMotionIdA.GetItemIndex(body.m_motionId));
        if (body.m_motionId.isValid())
          body.m_motionId = newId;
      }
    }

    {
      hkArray<hknpMotionCinfo> &motions = pdata->m_motionCinfos;
      BSScrapArray<hknpMotionPropertiesId> oldMotionPropIdA(motions.getSize());
      for (int i = 0; i < motions.getSize(); ++i) {
        if (motions[i].m_motionPropertiesId.isValid())
          oldMotionPropIdA.AddUnique(motions[i].m_motionPropertiesId);
      }
      for (uint32_t i = 0; i < oldMotionPropIdA.QSize(); ++i) {
        hknpMotionProperties &properties = pdata->m_motionProperties.expandOne();
        properties = spSystemData->m_motionProperties[oldMotionPropIdA[i].value()];
      }
      for (int i = 0; i < motions.getSize(); ++i) {
        const hknpMotionPropertiesId &id = motions[i].m_motionPropertiesId;
        hknpMotionPropertiesId newId(oldMotionPropIdA.GetItemIndex(id));
        if (id.isValid())
          motions[i].m_motionPropertiesId = newId;
      }
    }

    {
      BSScrapArray<hknpMaterialId> oldMaterialIdA(pdata->m_bodyCinfos.getSize());
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        if (pdata->m_bodyCinfos[i].m_materialId.isValid())
          oldMaterialIdA.AddUnique(pdata->m_bodyCinfos[i].m_materialId);
      }
      for (uint32_t i = 0; i < oldMaterialIdA.QSize(); ++i) {
        hknpMaterial &material = pdata->m_materials.expandOne();
        material = spSystemData->m_materials[oldMaterialIdA[i].value()];
      }
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        hknpBodyCinfo &body = pdata->m_bodyCinfos[i];
        hknpMaterialId newId(oldMaterialIdA.GetItemIndex(body.m_materialId));
        if (body.m_materialId.isValid())
          body.m_materialId = newId;
      }
    }

    for (int i = 0; i < spSystemData->m_constraintCinfos.getSize(); ++i) {
      int iBodyA =
          spSystemData->m_constraintCinfos[i].m_bodyA.isValid()
              ? arBodyIdxA.GetItemIndex(spSystemData->m_constraintCinfos[i].m_bodyA.value())
              : -1;
      int iBodyB =
          spSystemData->m_constraintCinfos[i].m_bodyB.isValid()
              ? arBodyIdxA.GetItemIndex(spSystemData->m_constraintCinfos[i].m_bodyB.value())
              : -1;
      if (iBodyA != -1 && iBodyB != -1) {
        hknpConstraintCinfo &newConstraint = pdata->m_constraintCinfos.expandOne();
        newConstraint = spSystemData->m_constraintCinfos[i];
        newConstraint.m_bodyA = hknpBodyId(iBodyA);
        newConstraint.m_bodyB = hknpBodyId(iBodyB);
      }
    }

    for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i)
      pdata->m_referencedObjects.pushBack(pdata->m_bodyCinfos[i].m_shape);

    psystem = new bhkPhysicsSystem(*pdata);
    pdata->removeReference();
  }
  return psystem;
}
}   // namespace ns_bhkPhysicsSystem_CreateUniqueSystem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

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

// @f4 0x141d850a0
namespace ns_bhkRagdollSystem_CreateClone {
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
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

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

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 (class and member names)
class bhkRagdollSystem : public bhkPhysicsSystem {
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(bhkRagdollSystem* apDest, NiCloningProcess& arCloning);
};

// src: PC_PDB_2019 0x141d850a0
NiObject* bhkRagdollSystem::CreateClone(NiCloningProcess& arCloning)
{
    ScopedMemoryContext kContext(0x32);
    NiObject* pkClone = nullptr;
    arCloning.m_kCloneMap.GetAt(this, pkClone);
    if (pkClone) {
        return pkClone;
    }
    bhkRagdollSystem* pkNew = new bhkRagdollSystem;
    CopyMembers(pkNew, arCloning);
    return pkNew;
}
}   // namespace ns_bhkRagdollSystem_CreateClone

// @f4 0x141d85d20
namespace ns_bhkRagdollSystem_CreateRagdollInterface {
class hkbnpPhysicsInterface;

// Private views of the classes involved (layouts per the development-build symbols).
class hknpWorld;
class hknpRagdoll : public hkReferencedObject
{
public:
    void* pUnknown10;
    hknpWorld* m_world;  // 18 (private view)
};

class hkbnpRagdollInterface : public hkReferencedObject
{
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
};

class bhkWorld;
class hknpWorld
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
    void* pUnknown490;
    void* pUnknown498;
    void* pUnknown4A0;
    void* pUnknown4A8;
    void* pUnknown4B0;
    void* pUnknown4B8;
    void* pUnknown4C0;
    void* pUnknown4C8;
    void* pUnknown4D0;
    void* pUnknown4D8;
    void* pUnknown4E0;
    void* pUnknown4E8;
    void* pUnknown4F0;
    void* pUnknown4F8;
    void* pUnknown500;
    void* pUnknown508;
    void* pUnknown510;
    void* pUnknown518;
    void* pUnknown520;
    void* pUnknown528;
    void* pUnknown530;
    void* pUnknown538;
    void* pUnknown540;
    void* pUnknown548;
    void* pUnknown550;
    void* pUnknown558;
    void* pUnknown560;
    void* pUnknown568;
    void* pUnknown570;
    void* pUnknown578;
    void* pUnknown580;
    void* pUnknown588;
    void* pUnknown590;
    void* pUnknown598;
    void* pUnknown5A0;
    void* pUnknown5A8;
    void* pUnknown5B0;
    void* pUnknown5B8;
    void* pUnknown5C0;
    void* pUnknown5C8;
    void* pUnknown5D0;
    void* pUnknown5D8;
    void* pUnknown5E0;
    void* pUnknown5E8;
    void* pUnknown5F0;
    void* pUnknown5F8;
    void* pUnknown600;
    void* pUnknown608;
    void* pUnknown610;
    void* pUnknown618;
    void* pUnknown620;
    void* pUnknown628;
    void* pUnknown630;
    void* pUnknown638;
    void* pUnknown640;
    void* pUnknown648;
    void* pUnknown650;
    void* pUnknown658;
    void* pUnknown660;
    void* pUnknown668;
    void* pUnknown670;
    void* pUnknown678;
    void* pUnknown680;
    void* pUnknown688;
    void* pUnknown690;
    void* pUnknown698;
    void* pUnknown6A0;
    void* pUnknown6A8;
    void* pUnknown6B0;
    void* pUnknown6B8;
    void* pUnknown6C0;
    void* pUnknown6C8;
    bhkWorld* pOwner;  // 6D0 (owning bhkWorld)
};

class bhkWorld
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    hkbnpPhysicsInterface* pPhysicsInterface;  // 30
};


class bhkRagdollSystem
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    hknpRagdoll* pRagdoll;  // 18
    bhkWorld* GetWorld() const
    {
        bhkWorld* world = 0;
        if (pRagdoll && pRagdoll->m_world)
            world = pRagdoll->m_world->pOwner;
        return world;
    }
    hkbnpRagdollInterface* CreateRagdollInterface() const;
};

// src: PC_PDB_2019 0x141d85d20
hkbnpRagdollInterface* bhkRagdollSystem::CreateRagdollInterface() const
{
    hkbnpRagdollInterface* ragdollInterface = 0;
    if (pRagdoll)
        ragdollInterface = new hkbnpRagdollInterface(GetWorld()->pPhysicsInterface, pRagdoll);
    return ragdollInterface;
}
}   // namespace ns_bhkRagdollSystem_CreateRagdollInterface

// @f4 0x141d888d0
namespace ns_hkArrayBase_hknpBodyCinfo_setSize {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141d888d0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned char m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpBodyCinfo_setSize

// @f4 0x141d88bf0
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_setSize {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned char m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141d88bf0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }
};

template void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_setSize
