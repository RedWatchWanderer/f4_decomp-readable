// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>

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
