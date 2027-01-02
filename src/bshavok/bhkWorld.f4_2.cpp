// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <xmmintrin.h>
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class hkClass;

// @f4 0x141d6e1c0  bshavok/bhkWorld.cpp:846
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

class NiObject {
protected:
    NiObject();
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
    unsigned refCount;
};
struct hknpWorldCinfo;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
struct StepListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    StepListenerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
class BSReadWriteLock {
public:
    unsigned writerThread;
    volatile unsigned lock;
    BSReadWriteLock();
};
class bhkCharProxyManager {
public:
    bhkCharProxyManager();
    char managerData[0x70];
};
class bhkCharRigidBodyManager {
public:
    bhkCharRigidBodyManager();
    char managerData[0x70];
};
class hclWorld : public hkReferencedObject {
public:
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    struct Options { bool m_onTheFlyNotifications; Options(); };
    hclWorld(const Options &options);
    char worldData[0xa0 - sizeof(hkReferencedObject)];
};
class hclBSWorld : public hclWorld {
public:
    virtual ~hclBSWorld();
    BSReadWriteLock lock;
    hclBSWorld(const Options &options) : hclWorld(options) {}
    static void *operator new(size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)); }
};
class hknpBSWorld : public hkReferencedObject {
public:
    char worldState[0x330 - sizeof(hkReferencedObject)];
    float tau;
    char solverData[12];
    hkSimdFloat32 damping;
};
class bhkTrapListener;
class bhkWorld : public NiObject {
public:
    hkRefPtr<hkReferencedObject> spTaskQueue;
    StepListenerArray StepListenerA;
    hkRefPtr<hkReferencedObject> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char *pClothStepBuffer;
    int iClothStepBufferSize, eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau, fOriginalDamping;
    bool bGlobalWindActivated, bAdded, bEnabled;
    bhkWorld(const hknpWorldCinfo &arhknpWInfo);
    virtual ~bhkWorld();
    virtual const NiRTTI* GetRTTI() const;
    virtual bool Update(unsigned int);
    virtual void Init(const hknpWorldCinfo &arhknpWInfo);
};
extern unsigned bhkWorld_iCount;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x33; }
    ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x141d6e1c0
bhkWorld::bhkWorld(const hknpWorldCinfo &arhknpWInfo)
  : Origin(hkVector4f::getConstant<HK_QUADREAL_0>()), eAdditionMode(2), pTrapListener(0),
    bGlobalWindActivated(true), bAdded(false), bEnabled(false) {
    ++bhkWorld_iCount;
    MemoryContext context;
    hclWorld::Options options;
    options.m_onTheFlyNotifications = true;
    spClothWorld.setAndDontIncrementRefCount(new hclBSWorld(options));
    pClothStepBuffer = 0;
    iClothStepBufferSize = 0;
    // The partial vtable omits slots before Init. Match the direct ctor call.
    bhkWorld::Init(arhknpWInfo);
    fOriginalTau = spWorldNP->tau;
    fOriginalDamping = spWorldNP->damping.getReal();
}
#pragma pop_macro("g_vectorfConstants")
