// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "NiObject.h"

// @f4 0x141dc2a90
namespace ns_bhkCharProxyController_dtor {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
};
class hknpBodyManager {
public:
  void clearAllPropertiesFromBody(hknpBodyId bodyId);
};
class hknpWorld {
public:
  char pad000[0x10];
  hknpBodyManager m_bodyManager;
  char pad011[0x690 - 0x11];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline void clearAllPropertiesFromBody(hknpBodyId bodyId) {
    m_threadSafetyCheck.acquireWriteAccess();
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
    m_threadSafetyCheck.releaseWriteAccess();
  }
};

class hknpCharacterProxyListener;
class hknpCharacterProxy {
public:
  void removeListener(hknpCharacterProxyListener *listener);
};
class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
  void clearOverlappingTriggers();
};
class hknpCharacterProxyListener : public hkReferencedObject {
public:
  virtual ~hknpCharacterProxyListener() {}
};

class bhkCharacterController;
class bhkWorld {
public:
  bool UnregisterCharacterForNextUpdate(bhkCharacterController &arCon);
  char pad00[0x60];
  hknpWorld *pWorld;
};

class bhkCharacterController {
public:
  virtual ~bhkCharacterController();
  virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63();
  virtual bhkWorld *GetbhkWorldImpl() const;
  virtual hknpBodyId GetBodyIdImpl() const;
  bhkWorld *GetbhkWorld() const { return GetbhkWorldImpl(); }
  hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
  char pad08[0x448];
};

class bhkCharacterProxy {
public:
  virtual ~bhkCharacterProxy();
  char pad08[0x8];
  hknpBSCharacterProxy *pProxy;
  char pad18[0x440 - 0x18];
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    void *heap;
    unsigned char local[Bytes];
  };
  void *GetData() { return isLocal ? local : heap; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *GetData() { return static_cast<T *>(Allocator::GetData()); }
  unsigned Find(const T &item) {
    unsigned index = -1;
    for (int i = 0; static_cast<unsigned>(i) < size && index == -1; ++i)
      if (GetData()[i] == item)
        index = i;
    return index;

  }
  void RemoveFast(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(T));
    --size;
  }
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
  virtual ~bhkCharProxyController();
  hkVector4f CachedPredictedPosition;
  bhkCharacterProxy Proxy;
  unsigned NoSupportShapeKey;
  bool bNoStairFixup;
  void *pDeferredCommands;
};

extern BSSpinLock ProxyControllerALock;
extern BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<0xa0> > ProxyControllerA;

// src: PC_PDB_2019 0x141dc2a90
bhkCharProxyController::~bhkCharProxyController() {
  {
    BSAutoLock<BSSpinLock> lock(ProxyControllerALock);
    bhkCharProxyController *self = this;
    unsigned index = ProxyControllerA.Find(self);
    if (index != -1)
      ProxyControllerA.RemoveFast(index);
  }
  Proxy.pProxy->clearOverlappingTriggers();
  bhkWorld *world = GetbhkWorld();
  if (world) {
    if (Proxy.pProxy)
      Proxy.pProxy->removeListener(this);
    world->UnregisterCharacterForNextUpdate(*this);
    hknpWorld *npWorld = world->pWorld;
    if (npWorld) {
      hknpBodyId bodyId = GetBodyId();
      npWorld->clearAllPropertiesFromBody(bodyId);
    }
  }
}
}   // namespace ns_bhkCharProxyController_dtor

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

// @f4 0x141dc5130
namespace ns_bhkCharProxyController_InitPhysicsSystemImpl {
class hknpShape : public hkReferencedObject {};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int value)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
};

enum hknpBodyFlags { PROXY_BODY_FLAGS = 0x4000100 };

struct hknpBodyCinfo {
  hknpBodyCinfo();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};

struct hknpMaterial {
  hknpMaterial();

  const char *m_name;
  hkUint32 m_isExclusive;
  hkInt32 m_flags;
  hkUint8 m_triggerType;
  unsigned char m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
  unsigned char m_frictionCombinePolicy, m_restitutionCombinePolicy;
  hkHalf m_weldingTolerance;
  float m_maxContactImpulse, m_fractionOfClippedImpulseToApply;
  unsigned char m_massChangerCategory;
  hkHalf m_massChangerHeavyObjectFactor;
  char contactSettings[0x28];
};

struct hknpMotionPropertiesId : hkHandle<hkUint16, 0xffff, struct MotionPropertiesTag> {
  explicit hknpMotionPropertiesId(int id) : hkHandle<hkUint16, 0xffff, MotionPropertiesTag>(id) {}
};
class hknpMotionCinfo {
public:
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo();
  void initializeAsKeyFramed(const hknpBodyCinfo *, int);
};

class hknpMotionProperties;
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();

  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<struct hknpConstraintCinfo> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};

class bhkWorld;
class bhkPhysicsSystem : public NiRefObject {
public:
  void* spSystemData;
  void* spSystemInstance;
  bool ActivateOnAdd;
  void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  bhkPhysicsSystem(hknpPhysicsSystemData&);
  bool CreateInstance(bhkWorld&, const hkTransformf&);
};
class bhkCharacterControllerCinfo {
public:
  virtual ~bhkCharacterControllerCinfo();
  void* pObject;
  unsigned iColFilter;
  bhkWorld* pWorld;
  char characterProperties[0xa0 - 0x20];
};
struct hknpCharacterProxyCinfo {
  char referenceData[16];
  hkVector4f m_position;
  hkVector4f m_orientation;
};
class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
public:
  hknpCharacterProxyCinfo ProxyInfo;
};
class bhkCharacterController {
public:
  virtual ~bhkCharacterController();
  char collisionObject[0x18];
  bhkPhysicsSystem* spSystem;
  unsigned uiSystemBodyIdx;
  hknpShape* GetShape() const;
};
class bhkCharProxyController : public bhkCharacterController {
  virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&);
};
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

// src: PC_PDB_2019 0x141dc5130
void bhkCharProxyController::InitPhysicsSystemImpl(const bhkCharacterControllerCinfo& arInfo) {
  const bhkCharProxyControllerCinfo& info = static_cast<const bhkCharProxyControllerCinfo&>(arInfo);
  hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
  hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
  body.m_flags.orWith(PROXY_BODY_FLAGS);
  body.m_collisionFilterInfo = info.iColFilter;
  body.m_position = info.ProxyInfo.m_position;
  body.m_orientation = info.ProxyInfo.m_orientation;
  body.m_shape = GetShape();
  body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
  data->m_referencedObjects.pushBack(body.m_shape);
  hknpMotionCinfo& motion = data->m_motionCinfos.expandOne();
  motion.initializeAsKeyFramed(&body, 1);
  motion.m_motionPropertiesId = hknpMotionPropertiesId(0xffff);
  data->m_materials.expandOne();
  bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
  bhkPhysicsSystem* previous = spSystem;
  if (previous != system) {
    if (system) system->IncRefCount();
    spSystem = system;
    if (previous) previous->DecRefCount();
  }
  spSystem->ActivateOnAdd = true;
  data->removeReference();
  uiSystemBodyIdx = 0;
  if (info.pWorld) spSystem->CreateInstance(*info.pWorld, g_vectorfConstants_29_m128_f32_0);
}
}   // namespace ns_bhkCharProxyController_InitPhysicsSystemImpl

// @f4 0x141dc5b70
namespace ns_bhkCharProxyController_SetTransformImpl {
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;      // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write

struct World
{
    char pad00[0x60];
    void* lockTarget;           // 0x60
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock
{
    void* target;
    int mode;

    explicit WorldLock(World* world) throw()
    {
        mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                target = world->lockTarget;
                if (target)
                    hknpBSWorld_markForWrite(target);
            }
            else
                target = 0;
        }
        else
        {
            mode = 2;
            target = 0;
        }
    }

    ~WorldLock() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkTransformf
{
    void set(const hkTransformf& o)
    {
        m_rotation[0].m_quad = o.m_rotation[0].m_quad;
        m_rotation[1].m_quad = o.m_rotation[1].m_quad;
        m_rotation[2].m_quad = o.m_rotation[2].m_quad;
        m_translation.m_quad = o.m_translation.m_quad;
    }
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hknpCharacterProxyInternals
{
public:
    void updatePhantom();
};

class bhkCharProxyController;

class hknpCharacterProxy
{
    friend class bhkCharProxyController;
public:
    char pad00[0x38];
    void* pPhantom;                 // 0x38
    hkTransformf transform;         // 0x40
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
};

class bhkCharacterProxy
{
public:
    hknpCharacterProxy* pProxy;     // 0x00
};

class bhkCharProxyController
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
protected:
    virtual void SetTransformImpl(const hkTransformf& arTransformC);
public:
    virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual World* GetWorld();

    char pad08[0x470 - 8];
    bhkCharacterProxy Proxy;        // 0x470
};

// src: PC_PDB_2019 0x141dc5b70
void bhkCharProxyController::SetTransformImpl(const hkTransformf& arTransformC)
{
    WorldLock lock(GetWorld());
    hknpCharacterProxy* proxy = Proxy.pProxy;
    proxy->transform.set(arTransformC);
    if (proxy->pPhantom)
        hknpCharacterProxy::getInternals(proxy)->updatePhantom();
}
}   // namespace ns_bhkCharProxyController_SetTransformImpl

// @f4 0x141dc5ca0
namespace ns_bhkCharProxyController_IntegrateStepImpl {
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The 16-byte aligned heap block of a BSTArray.  src: PC_PDB_2019 BSTAlignedHeapArrayAllocator<16>::Allocator
class Unknown_Allocator {
public:
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// Havok's memory allocator interface.  src: Havok SDK (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc.  src: Havok SDK
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: Havok SDK (hkArray)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0) {
            Allocator::get().bufFree(m_data, (capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Havok's 4-float vector.  src: Havok SDK (hkVector4f)
struct hkVector4f {
    __m128 m_quad;
};

// The times of a simulation step.  src: PC_PDB_2019 hkStepInfo
class hkStepInfo {
public:
    float m_startTime;
    float m_endTime;
    float m_deltaTime;
    float m_invDeltaTime;
};

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy {
public:
    // One interaction of the proxy with an object.  src: PC_PDB_2019 hknpCharacterProxy::ObjectInteraction
    struct ObjectInteraction {
        hkVector4f m_position;
        hkVector4f m_impulse;
        uint64_t m_bodyId;
        uint64_t m_shapeKey;
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    int m_maxCastIterations;
};

typedef hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> Unknown_Interactions;

class bhkCharProxyManager {
public:
    // Object interactions waiting to be applied.  src: PC_PDB_2019 bhkCharProxyManager::DeferredHkObjectInteractionsCmd
    struct DeferredHkObjectInteractionsCmd {
        DeferredHkObjectInteractionsCmd(const DeferredHkObjectInteractionsCmd& other);
        explicit DeferredHkObjectInteractionsCmd(hknpCharacterProxy* proxy) : pHkCharacterProxy(proxy) {}

        hknpCharacterProxy* pHkCharacterProxy;
        Unknown_Interactions ObjectInteractionsA;
    };
};

// A BSTArray of deferred interaction commands on the aligned heap.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_CmdArray : public Unknown_Allocator, public BSTArrayBase {
public:
    typedef bhkCharProxyManager::DeferredHkObjectInteractionsCmd Cmd;

    Cmd& operator[](uint32_t index) { return static_cast<Cmd*>(pBuffer)[index]; }

    uint32_t Add(const Cmd& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Cmd));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<Cmd*>(pBuffer) + index) Cmd(item);
        }
        return index;
    }
};

// A BSTArray of other deferred commands on the aligned heap.
class Unknown_OtherArray : public Unknown_Allocator, public BSTArrayBase {
};

// The commands a thread defers for the character proxies.  src: PC_PDB_2019 bhkCharProxyManager::ThreadLocalCharRBDeferredCmds
struct ThreadLocalCharRBDeferredCmds {
    Unknown_OtherArray HandleBumpedCharacterCmdA;
    Unknown_OtherArray AddDynamicBodyContactCmdA;
    Unknown_OtherArray TriggerVolumeEventCmdA;
    Unknown_CmdArray DeferredHkObjectInteractionsCmdA;
};

class hkReferencedObject;
// The collision objects whose release is deferred.
class Unknown_ReleaseArray;

// A character proxy.  src: PC_PDB_2019 bhkCharacterProxy
class bhkCharacterProxy {
public:
    void Integrate(hkStepInfo& arStepInfo, Unknown_Interactions* apInteractions);

    uint64_t unk00;
    uint64_t unk08;
    hknpCharacterProxy* spProxyNP;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
};

// A listener of a Havok character proxy.  src: PC_PDB_2019 hknpCharacterProxyListener
class hknpCharacterProxyListener {
public:
    virtual ~hknpCharacterProxyListener();

    uint64_t unk08;
};

// A character controller.  src: PC_PDB_2019 bhkCharacterController
class bhkCharacterController {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void GetLinearVelocityImpl(hkVector4f& arVelocity) const;
    virtual bool IntegrateStepImpl(Unknown_ReleaseArray* apDeferredReleaseColObjs);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    bool HasSingleCast() const { return ((iFlags >> 20) & 1) != 0; }

    uint32_t iFlags;
    uint32_t eWantState;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
};

extern float real_43fa0000;

// bhkCharacterProxy::ClearCollectorCollisionData  src: PC_PDB_2019 0x141e1d100
void bhkCharacterProxy_GatherCollectorCollisionObjects(bhkCharacterProxy* proxy, Unknown_ReleaseArray* apDeferredReleaseColObjs);

// A character controller that moves a Havok character proxy.  src: PC_PDB_2019 bhkCharProxyController
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    bool IntegrateStepImpl(Unknown_ReleaseArray* apDeferredReleaseColObjs);

    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    uint32_t NoSupportShapeKey;
    bool bNoStairFixup;
    ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// Integrates the proxy over the step, collecting its object interactions as a deferred command when the controller
// defers them.  src: PC_PDB_2019 0x141dc5ca0
bool bhkCharProxyController::IntegrateStepImpl(Unknown_ReleaseArray* apDeferredReleaseColObjs)
{
    GetLinearVelocityImpl(OutVelocity);
    hknpCharacterProxy* proxy = Proxy.spProxyNP;
    __m128 squared = _mm_mul_ps(OutVelocity.m_quad, OutVelocity.m_quad);
    __m128 xySum = _mm_add_ps(_mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(0, 0, 0, 0)));
    __m128 z = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 lengthSquared = _mm_add_ps(xySum, z);
    bNoStairFixup = _mm_cvtss_f32(lengthSquared) > real_43fa0000;
    if (!(StepInfo.m_deltaTime <= 0.0f)) {
        if (apDeferredReleaseColObjs) {
            bhkCharacterProxy_GatherCollectorCollisionObjects(&Proxy, apDeferredReleaseColObjs);
        }
        proxy->m_maxCastIterations = HasSingleCast() ? 1 : 10;
        Unknown_Interactions* interactions = nullptr;
        if (pDeferredCommands) {
            bhkCharProxyManager::DeferredHkObjectInteractionsCmd cmd(Proxy.spProxyNP);
            uint32_t index = pDeferredCommands->DeferredHkObjectInteractionsCmdA.Add(cmd);
            interactions = &pDeferredCommands->DeferredHkObjectInteractionsCmdA[index].ObjectInteractionsA;
        }
        Proxy.Integrate(StepInfo, interactions);
        proxy->m_maxCastIterations = 10;
    }
    return true;
}
}   // namespace ns_bhkCharProxyController_IntegrateStepImpl

// @f4 0x141dc5ef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkCharProxyController_GetCurrentCollisionsImpl {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }

    // Makes room for auiCount elements in all.
    void Reserve(uint32_t auiCount)
    {
        if (auiCount > this->capacity)
            SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
    }

    // Appends a copy of arItem.
    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray: a BSTArray on the scrap heap)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// src: Havok SDK (hknpBody, 0x90 bytes)
class hknpBody
{
public:
    char cData[0x90];
};

// src: Havok SDK (hknpWorld)
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: Havok SDK (hknpCharacterProxy contact, 0x40 bytes)
struct hknpCharacterProxyContact
{
    char cData00[0x28];
    hknpBodyId m_bodyId;   // 0x28
    char cData2C[0x40 - 0x2c];
};

// src: Havok SDK (hknpCharacterProxy)
class hknpCharacterProxy
{
public:
    char cData00[0x10];
    hknpCharacterProxyContact* m_manifold;   // 0x10
    int m_manifoldSize;                      // 0x18
};

// src: PC_PDB_2019 (bhkWorld: the game's wrapper of the Havok world)
class bhkWorld
{
public:
    char cData00[0x60];
    hknpWorld* pWorld;   // 0x60
};

// src: Havok SDK (hknpCharacterProxyListener: the proxy's callback interface, 0x10 bytes)
class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener();

    unsigned __int64 uiMemSizeAndRefCount;
};

// src: PC_PDB_2019 (bhkCharacterProxy: the game's holder of the Havok character proxy)
class bhkCharacterProxy
{
public:
    virtual ~bhkCharacterProxy();

    unsigned __int64 uiRefCount;            // 0x08
    hknpCharacterProxy* pCharacterProxy;    // 0x10
};

// src: PC_PDB_2019 (bhkCharacterController; vtable slots from the image: 63 SetWorldImpl, 69 GetCurrentCollisionsImpl)
class bhkCharacterController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void SetWorldImpl(bhkWorld* apWorld);
    virtual bhkWorld* GetWorldImpl();   // the counterpart of SetWorldImpl
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();

private:
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA) = 0;

protected:
    char cData008[0x450 - 0x8];
};

// src: PC_PDB_2019 (bhkCharProxyController, 0x8c0 bytes)
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
private:
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA);

    char cData460[0x470 - 0x460];
    bhkCharacterProxy Proxy;   // 0x470
};

// src: PC_PDB_2019 0x141dc5ef0
bool bhkCharProxyController::GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA)
{
    hknpCharacterProxy* pProxy = Proxy.pCharacterProxy;
    hknpWorld* pHavokWorld = GetWorldImpl() ? GetWorldImpl()->pWorld : 0;
    arColA.Reserve(arColA.QSize() + pProxy->m_manifoldSize);
    if (pHavokWorld)
    {
        for (int i = 0; i < pProxy->m_manifoldSize; ++i)
        {
            hknpBodyId kBodyId = pProxy->m_manifold[i].m_bodyId;
            const hknpBody* pBody;
            {
                hknpReadLock kLock(pHavokWorld->m_threadSafetyCheck);
                pBody = &pHavokWorld->m_bodies[kBodyId.m_serialAndIndex];
            }
            arColA.Add(pBody);
        }
    }
    return true;
}
}   // namespace ns_bhkCharProxyController_GetCurrentCollisionsImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141dc6040
namespace ns_bhkCharProxyController_CheckPenetrationImpl {
class hkTransformf;
class hknpCollisionFilter;
class hknpShape;

struct hknpBody {
    char m_transform[0x40];
    unsigned m_flags;
    unsigned m_collisionFilterInfo;
    const hknpShape *m_shape;
    char pad50[0x70 - 0x50];
    unsigned short m_materialId;
    char pad72[0x88 - 0x72];
    unsigned long long m_userData;
};

struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned long long m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
    hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpClosestPointsQuery : hknpCollisionQuery {
    const hknpShape *m_shape;
    float m_maxDistance;
    const hknpBody *m_body;
    hknpClosestPointsQuery(const hknpBody &body, float maxDistance) {
        m_filterData.m_materialId = body.m_materialId;
        m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_filterData.m_userData = body.m_userData;
        m_shape = body.m_shape;
        m_maxDistance = maxDistance;
        m_body = &body;
    }
};

struct hknpCollisionResult {
    char pad00[0x4c];
    unsigned m_hitShapeCollisionFilterInfo;
    char pad50[0x60 - 0x50];
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
};

class hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector {
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    char pad08[0x18];
    hknpCollisionResult *m_hits;
    int m_numHits;
    char pad2c[0x400 - 0x2c];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessScope {
    hknpThreadSafetyCheck &check;
    ReadAccessScope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ReadAccessScope() { check.releaseReadAccess(); }
};

class hknpWorld {
public:
    struct QueryState {
        char configuration[0x5e8];
        hknpCollisionFilter *m_filter;
    };
    char bodyState[0x150];
    QueryState *m_queryState;
    char worldState[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpCollisionFilter *getCollisionQueryFilter() {
        ReadAccessScope access(m_threadSafetyCheck);
        return m_queryState->m_filter;
    }
    void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &, hknpCollisionQueryCollector *) const;
};

class bhkWorld {
public:
    char worldState[0x60];
    hknpWorld *spWorldNP;
};

enum COL_LAYER {};

class bhkCharacterController {
protected:
    static bool CheckLayerPenetration(COL_LAYER aeLayer);
};

class bhkCharProxyController : public bhkCharacterController {
public:
    virtual void pad00();
    virtual void pad01();
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void pad09();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void pad61();
    virtual void pad62();
    virtual void pad63();
    virtual bhkWorld *GetWorld();
    virtual void pad65();
    virtual const hknpBody *GetBody();
private:
    virtual bool CheckPenetrationImpl();
};

// src: PC_PDB_2019 0x141dc6040
bool bhkCharProxyController::CheckPenetrationImpl() {
    bool result = false;
    if (GetWorld()) {
        hknpWorld *world = GetWorld()->spWorldNP;
        if (world) {
            hknpUniqueBodyIdHitCollector collector;
            const hknpBody &body = *GetBody();
            hknpClosestPointsQuery query(body, 0.0f);
            query.m_filter = world->getCollisionQueryFilter();
            world->getClosestPoints(query, *(const hkTransformf *)body.m_transform, &collector);
            for (int i = 0; i < collector.m_numHits && !result; ++i)
                result = CheckLayerPenetration(COL_LAYER(collector.m_hits[i].m_hitShapeCollisionFilterInfo & 0x7f));
        }
    }
    return result;
}
}   // namespace ns_bhkCharProxyController_CheckPenetrationImpl

// @f4 0x141dc7b90
namespace ns_bhkCharacterProxy_Integrate {
class bhkWorld;
class hknpAllHitsCollector;

class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime;       // 00
    hkPadSpu<float> m_endTime;         // 04
    hkPadSpu<float> m_deltaTime;       // 08
    hkPadSpu<float> m_invDeltaTime;    // 0C
};

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint8 m_data[0x28];
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    const hkVector4f& getGravity()
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead

    hkUint8 pad000[0x5b0];
    hkVector4f m_gravity;                       // 5B0
    hkUint8 pad5c0[0x690 - 0x5c0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
    hkUint8 pad6b8[0x6d0 - 0x6b8];
    bhkWorld* pbhkWorld;                        // 6D0
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                {
                    if (eType == kRead)
                        pWorld->hknpBSWorld_markForRead();
                    else
                        pWorld->markForWrite();
                }
            }
            else
                pWorld = 0;
        }
        else
        {
            eType = kNone;
            pWorld = 0;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class hknpAllHitsCollector
{
public:
    virtual ~hknpAllHitsCollector();
};

class bhkCharacterPointCollector : public hknpAllHitsCollector
{
public:
    bhkCharacterPointCollector(hknpBodyId aBodyId, bhkWorld* apWorld, bhkCharacterPointCollector* apIgnoredCollector);
    virtual ~bhkCharacterPointCollector();
    void handleCollisions();

    hkUint8 pad008[0x400 - 0x8];
    bhkWorld* pWorld;   // 400
    hkUint8 pad408[0x420 - 0x408];
};

class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct ObjectInteraction;

    void integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector,
        hknpAllHitsCollector& startPointCollector, hkArray<ObjectInteraction, hkContainerHeapAllocator>* objectInteractionsOut);

    hkUint8 pad10[0x30 - 0x10];
    hknpBodyId m_bodyId;   // 30
};

class bhkCharacterProxy : public NiObject
{
public:
    void Integrate(hkStepInfo& arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>* apObjectInteractionsOut);
    hknpBSWorld* GethknpBSWorld();   // GethknpBSWorldRw

    hkRefPtr<hkReferencedObject> spProxyNP;                        // 10
    hkUint8 pad18[0x20 - 0x18];
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;   // 20
};

// src: PC_PDB_2019 0x141dc7b90
void bhkCharacterProxy::Integrate(hkStepInfo& arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>* apObjectInteractionsOut)
{
    hknpCharacterProxy* pProxy = static_cast<hknpCharacterProxy*>(spProxyNP.val());
    if (pProxy)
    {
        hknpBSWorld* pBSWorld = GethknpBSWorld();
        bhkWorld* pWorld = pBSWorld ? pBSWorld->pbhkWorld : 0;
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
#ifdef __clang__
        // The constructor uses aligned stores at +0x10. Align only the
        // temporary so the vfptr padding cannot move pWorld.
        static_assert(__builtin_offsetof(bhkCharacterPointCollector, pWorld) == 0x400, "collector world");
        alignas(16)
#endif
        bhkCharacterPointCollector castCollector(pProxy->m_bodyId, pWorld, &m_ignoredCollisionStartCollector);
        m_ignoredCollisionStartCollector.pWorld = pWorld;
        pProxy->integrateWithCollectors(arInfo, GethknpBSWorld()->getGravity(), castCollector, m_ignoredCollisionStartCollector, apObjectInteractionsOut);
        m_ignoredCollisionStartCollector.handleCollisions();
        m_ignoredCollisionStartCollector.pWorld = 0;
    }
}
}   // namespace ns_bhkCharacterProxy_Integrate
