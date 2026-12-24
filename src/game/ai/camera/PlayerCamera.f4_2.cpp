// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <float.h>
#include <new>

// @f4 0x141248a50
namespace ns_PlayerCamera_ctor {
class Actor;
class TESObjectREFR;
class TESCameraState;
struct IdleInputEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class BSIdleInputWatcher;
class PlayerCamera;

// The value every handle starts from: the invalid handle.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}
    explicit BSUntypedPointerHandle(uint32_t handle) : iHandle(handle) {}
    // Handles are copied through their value so the copy stays in memory, as in the engine.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t handle) : Handle(handle) {}
};

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

class hknpShape : public hkReferencedObject {};
class hknpBSWorld : public hkReferencedObject {};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

// The heap block of a BSTSmallArray, with room for SIZE bytes in place. The top bit of the capacity marks the
// in-place buffer.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacityAndLocal(0x80000000) {}

    uint32_t capacityAndLocal;
    union {
        void* heap;
        char local[SIZE];
    } data;
};

// BSTArrayBase::BSTArrayBase
void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() { BSTArrayBase_ctor(this); }
};

class TESCamera {
public:
    TESCamera();
    virtual ~TESCamera();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class BSInputEventReceiver {
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual ~BSInputEventReceiver();

    uint32_t uiCurrInputTimeCount;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;

template <class T> struct BSTSDMTraits {};
template <class Traits> struct BSTSingletonSDMOpStaticBuffer {};
template <class Traits> struct BSTSingletonSDMBase : public Traits {};

// The single instance is registered by the base constructor.
template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T> >, public Buffer<BSTSDMTraits<T> > {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_6 = static_cast<T*>(this); }
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue, BSEventNotifyControl_Stop };

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

class BSIdleInputWatcher {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    BSTEventSource<IdleInputEvent> idleInputSource;
};

class BSInputEnableManager {
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* sink);
    void RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* sink);
};

extern BSIdleInputWatcher* BSTSingletonSDMBase_pinstanceS_111;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_20;

extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV;   // BSSceneGraph::fDefaultWorldFOV
extern SettingT<INISettingCollection> BSSceneGraph_fDefault1stPersonFOV;   // BSSceneGraph::fDefault1stPersonFOV
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

void InitCameraShake();

class PlayerCamera : public TESCamera,
                     public BSInputEventReceiver,
                     public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>,
                     public BSTEventSink<IdleInputEvent>,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<OtherEventEnabledEvent> {
public:
    PlayerCamera();
    virtual ~PlayerCamera();
    virtual BSEventNotifyControl ProcessEvent(const IdleInputEvent& event, BSTEventSource<IdleInputEvent>* source);
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& event, BSTEventSource<UserEventEnabledEvent>* source);
    virtual BSEventNotifyControl ProcessEvent(const OtherEventEnabledEvent& event, BSTEventSource<OtherEventEnabledEvent>* source);

    BSPointerHandle<Actor> hCameraTarget;                                       // +0x64
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;       // +0x68
    BSTSmartPointer<TESCameraState> CameraStatesA[13];                          // +0xe0
    hknpBodyId CameraBodyId;                                                    // +0x148
    hkRefPtr<hknpShape> spCameraShape;                                          // +0x150
    hkRefPtr<hknpBSWorld> spPhysicsWorld;                                       // +0x158
    BSPointerHandle<Actor> hSavedCollidedActor;                                 // +0x160
    BSPointerHandle<TESObjectREFR> hCollisionIgnoredReference;                  // +0x164
    float fWorldFOV;                // +0x168
    float f1stPersonFOV;            // +0x16c
    float fFOVAdjustCurrent;        // +0x170
    float fFOVAdjustTarget;         // +0x174
    float fFOVAdjustPerSec;         // +0x178
    float fFOVAnimatorAdjust;       // +0x17c
    float fCollisionDistPercent;    // +0x180
    float fCurPlayerVisible;        // +0x184
    NiPoint3 bufferedCameraPos;     // +0x188
    float fHeading;                 // +0x194
    float fTimeInPitchZero;         // +0x198
    float fOriginalPitchToZero;     // +0x19c
    uint32_t uiFurnitureCollisionGroup;   // +0x1a0
    bool bAllowAutoVanityMode;      // +0x1a4
    bool bBowZoomedIn;              // +0x1a5
    bool bFreeRotationReady;        // +0x1a6
    bool bCameraPosBuffered;        // +0x1a7
    bool bZeroOutPitch;             // +0x1a8
    bool bAdjustFOV;                // +0x1a9
    bool bTrailerCameraMode;        // +0x1aa
    bool bPipboyMode;               // +0x1ab
    bool bSavedFadeOutCloseActors;  // +0x1ac
};

// src: PC_PDB_2019 0x141248a50
PlayerCamera::PlayerCamera()
    : hSavedCollidedActor(0),
      fWorldFOV(BSSceneGraph_fDefaultWorldFOV.uValue.f),
      f1stPersonFOV(BSSceneGraph_fDefault1stPersonFOV.uValue.f),
      fFOVAdjustCurrent(0.0f),
      fFOVAdjustTarget(0.0f),
      fFOVAdjustPerSec(0.0f),
      fFOVAnimatorAdjust(0.0f),
      fCollisionDistPercent(1.0f),
      fCurPlayerVisible(1.0f),
      fHeading(0.0f),
      fTimeInPitchZero(0.0f),
      fOriginalPitchToZero(0.0f),
      uiFurnitureCollisionGroup(0xffffffff),
      bAllowAutoVanityMode(!bDisableAutoVanityMode_G.uValue.b),
      bBowZoomedIn(false),
      bFreeRotationReady(true),
      bCameraPosBuffered(false),
      bZeroOutPitch(false),
      bAdjustFOV(true),
      bTrailerCameraMode(false),
      bPipboyMode(false),
      bSavedFadeOutCloseActors(true)
{
    InitCameraShake();
    BSTSingletonSDMBase_pinstanceS_111->idleInputSource.RegisterSink(this);
    BSTSingletonSDMBase_pinstanceS_20->RegisterForUserEventEnabled(this);
    BSTSingletonSDMBase_pinstanceS_20->RegisterForOtherEventEnabled(this);
}
}   // namespace ns_PlayerCamera_ctor

// @f4 0x141248c10
namespace ns_PlayerCamera_dtor {
struct State{virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void Stop();unsigned long long unk08;long refs;void Drop(){if(!_InterlockedDecrement(&refs))Delete(1);}};
struct Smart{State* ptr;void reset(){State* old=ptr;if(old){ptr=0;old->Drop();}}};
struct Ref{virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
void Reset(Ref*& p){if(p)p->Drop();p=0;}
struct SmallStorage{unsigned capacity;union{Smart* heap;Smart local[13];};void BSTSmallArrayHeapAllocatorCore_Deallocate();Smart* data(){return capacity>>31?local:heap;}};
struct SmallArray:SmallStorage,BSTArrayBase{void BSTArray_dtor_PlayerCamera();void clear(){if(data()){unsigned count=size;Smart* p=data();if(count)for(size_t n=count;n;--n,++p)if(p->ptr)p->ptr->Drop();BSTSmallArrayHeapAllocatorCore_Deallocate();size=0;}}};
extern void* PlayerCamera_vftable[];extern void* PlayerCamera_vftable_2[];extern void* PlayerCamera_vftable_3[];extern void* PlayerCamera_vftable_4[];extern void* PlayerCamera_vftable_5[];extern void* BSTEventSink_OtherEventEnabledEvent_vftable[];extern void* BSTEventSink_UserEventEnabledEvent_vftable[];extern void* BSTEventSink_IdleInputEvent_vftable[];
struct TLS{unsigned unk00;};extern unsigned tls_index;extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext{unsigned previous;MemoryContext(unsigned value):previous(etMemContextS_2){etMemContextS_2=value;}~MemoryContext(){etMemContextS_2=previous;}};
struct EventSource{void BSTEventSource_IdleInputEvent_UnregisterSink(void*);};struct Events{unsigned long long unk00,unk08,unk10,unk18;EventSource source;};extern Events* BSTSingletonSDMBase_pinstanceS_111;
struct EnableManager{void BSInputEnableManager_UnregisterForUserEventEnabled(void*);void BSInputEnableManager_UnregisterForOtherEventEnabled(void*);};extern EnableManager* BSTSingletonSDMBase_pinstanceS_20;
void FreeCameraShake_void();extern void* BSTSingletonSDMBase_pinstanceS_6;
// src: PC_PDB_2019 0x141248c10
struct PlayerCamera{void** vtable;unsigned long long unk08,unk10,unk18,unk20;State* current;unsigned long long unk30;void** receiver;unsigned long long unk40;void** idleSink;void** userSink;void** otherSink;unsigned singleton,target;SmallArray temp;Smart states[13];unsigned bodyId,unk14c;Ref* shape;Ref* world;void TESCamera_dtor();void PlayerCamera_dtor();};
void PlayerCamera::PlayerCamera_dtor(){
 vtable=PlayerCamera_vftable;receiver=PlayerCamera_vftable_2;idleSink=PlayerCamera_vftable_3;userSink=PlayerCamera_vftable_4;otherSink=PlayerCamera_vftable_5;
 if(current)current->Stop();for(unsigned i=0;i<13;++i)states[i].reset();
 {MemoryContext memoryContext(0x36);Reset(shape);}
 temp.clear();if(BSTSingletonSDMBase_pinstanceS_111)BSTSingletonSDMBase_pinstanceS_111->source.BSTEventSource_IdleInputEvent_UnregisterSink(&idleSink);if(BSTSingletonSDMBase_pinstanceS_20){BSTSingletonSDMBase_pinstanceS_20->BSInputEnableManager_UnregisterForUserEventEnabled(&userSink);BSTSingletonSDMBase_pinstanceS_20->BSInputEnableManager_UnregisterForOtherEventEnabled(&otherSink);}FreeCameraShake_void();
 Reset(world);Reset(shape);Smart* last=states+13;for(int i=12;i>=0;--i){--last;if(last->ptr)last->ptr->Drop();}temp.BSTArray_dtor_PlayerCamera();otherSink=BSTEventSink_OtherEventEnabledEvent_vftable;userSink=BSTEventSink_UserEventEnabledEvent_vftable;idleSink=BSTEventSink_IdleInputEvent_vftable;BSTSingletonSDMBase_pinstanceS_6=0;TESCamera_dtor();
}
}   // namespace ns_PlayerCamera_dtor

// @f4 0x141248ee0
namespace ns_PlayerCamera_SetCameraRoot {
class TESCamera;
struct MemoryManager {
  void *Allocate(size_t aSize, unsigned aAlignment, bool abAligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
};

class NiNode : public NiRefObject {};

struct NiNodePtr {
  NiNode *ptr;
  NiNodePtr &operator=(NiNode *rhs) {
    NiNode *old = ptr;
    if (old != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old) {
        unsigned newRefCount = _InterlockedDecrement(&old->refCount);
        if (newRefCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  bool inputEventHandlingEnabled;
  BSInputEventUser() : inputEventHandlingEnabled(true) {}
};

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
  TESCamera *camera;
  unsigned id;
  TESCameraState(TESCamera *owner, unsigned state) : camera(owner), id(state) {}
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
  static void operator delete(void *);
};

struct CameraStatePtr {
  TESCameraState *ptr;
  CameraStatePtr &operator=(TESCameraState *rhs) {
    TESCameraState *old = ptr;
    if (rhs != old) {
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old) {
        unsigned newRefCount = _InterlockedDecrement(&old->refCount);
        if (newRefCount == 0)
          delete old;
      }
    }
    return *this;
  }
};

struct Point3 {
  float x, y, z;
  Point3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class FirstPersonState : public TESCameraState {
public:
  virtual ~FirstPersonState();
  FirstPersonState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), startPos(FLT_MAX, FLT_MAX, FLT_MAX), startW(0), sittingNode(0), cameraNode(0),
        headNode(0), neckNode(0), zoomA(1.0f), zoomB(1.0f), zoomC(0),
        offsetX(0), offsetY(0), fov(1.0f), flagA(false), flagB(false),
        flagC(true), flagD(false), flagE(false) {}
  Point3 startPos;
  float startW;
  void *sittingNode;
  float quatW, quatX, quatY, quatZ;
  void *cameraNode, *headNode, *neckNode;
  float zoomA, zoomB, zoomC, offsetX, offsetY, fov;
  bool flagA, flagB, flagC, flagD, flagE;
};

class AutoVanityState : public TESCameraState {
public:
  virtual ~AutoVanityState();
  AutoVanityState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), timer(0) {}
  unsigned timer;
};

class IronSightsState : public TESCameraState {
public:
  virtual ~IronSightsState();
  IronSightsState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), weapon(0) {}
  void *weapon;
};

struct StatePtr {
  void *ptr;
  StatePtr() : ptr(0) {}
};

class PlayerCameraTransitionState : public TESCameraState {
public:
  virtual ~PlayerCameraTransitionState();
  PlayerCameraTransitionState(TESCamera *owner, unsigned state)
      : TESCameraState(owner, state), fromState(0), time(0), toState(),
        target(), field48(0), flagA(false), flagB(false) {}
  void *fromState;
  unsigned time;
  StatePtr toState;
  StatePtr target;
  unsigned field48;
  bool flagA, flagB;
};

class ThirdPersonState : public TESCameraState {
public:
  virtual ~ThirdPersonState();
  char body[0x105];
  bool cleared;
  char tail[10];
};

extern TESCameraState *VATSCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *FreeCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *FurnitureCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *TweenMenuCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *ThirdPersonState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *HorseCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *BleedoutCameraState_ctor(void *, TESCamera *, unsigned);
extern TESCameraState *DialogueCameraState_ctor(void *, TESCamera *, unsigned);

class TESCamera {
public:
  virtual ~TESCamera();
  virtual void SetCameraRoot(NiNode *apCameraRoot);
  void SetCameraState(TESCameraState *apNewState);
  char header[0x18];
  NiNodePtr spCameraRoot;
};

class PlayerCamera : public TESCamera {
public:
  virtual void SetCameraRoot(NiNode *apCameraRoot);
  char pad[0xb8];
  CameraStatePtr CameraStatesA[13];
};

// src: PC_PDB_2019 0x141248ee0
void PlayerCamera::SetCameraRoot(NiNode *apCameraRoot) {
  MemoryContext context(0x56);
  spCameraRoot = apCameraRoot;
  CameraStatesA[0] = new FirstPersonState(this, 0);
  CameraStatesA[1] = new AutoVanityState(this, 1);
  void *mem = TESCameraState::operator new(0x60);
  CameraStatesA[2] = mem ? VATSCameraState_ctor(mem, this, 2) : 0;
  mem = TESCameraState::operator new(0x58);
  CameraStatesA[3] = mem ? FreeCameraState_ctor(mem, this, 3) : 0;
  CameraStatesA[4] = new IronSightsState(this, 4);
  mem = TESCameraState::operator new(0x158);
  CameraStatesA[9] = mem ? FurnitureCameraState_ctor(mem, this, 9) : 0;
  CameraStatesA[5] = new PlayerCameraTransitionState(this, 5);
  mem = TESCameraState::operator new(0x58);
  CameraStatesA[6] = mem ? TweenMenuCameraState_ctor(mem, this, 6) : 0;
  mem = TESCameraState::operator new(0x138);
  CameraStatesA[7] = mem ? ThirdPersonState_ctor(mem, this, 7) : 0;
  static_cast<ThirdPersonState *>(CameraStatesA[7].ptr)->cleared = false;
  mem = TESCameraState::operator new(0x138);
  CameraStatesA[8] = mem ? ThirdPersonState_ctor(mem, this, 8) : 0;
  mem = TESCameraState::operator new(0x148);
  CameraStatesA[10] = mem ? HorseCameraState_ctor(mem, this, 10) : 0;
  mem = TESCameraState::operator new(0x1a0);
  CameraStatesA[11] = mem ? BleedoutCameraState_ctor(mem, this, 11) : 0;
  mem = TESCameraState::operator new(0x220);
  CameraStatesA[12] = mem ? DialogueCameraState_ctor(mem, this, 12) : 0;
  SetCameraState(CameraStatesA[0].ptr);
}
}   // namespace ns_PlayerCamera_SetCameraRoot

// @f4 0x141250390
namespace ns_hknpWorld_createDynamicBody {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};
typedef hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant> hknpBodyQualityId;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> {};
typedef hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant> hknpMotionPropertiesId;


class hkLocalFrame : public hkReferencedObject {};
class hknpShape;
class hknpBody {
public:
    enum SpuFlagsEnum { DEFAULT_SPU_FLAGS = 0 };
};

struct hknpCollisionFlags {
    hkUint32 m_storage;
};

struct hknpBodyCinfo {
    hknpBodyCinfo(const hknpBodyCinfo&);

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUint64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

struct hknpMotionCinfo {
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

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode { DO_NOT_ADD_BODY, ADD_BODY_NOW, ADD_BODY_LATER };
    enum AdditionFlagsEnum { NO_ADDITION_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    hknpBodyId createDynamicBody(const hknpBodyCinfo& bodyCinfo, const hknpMotionCinfo& motionCinfo,
                                 AdditionMode additionMode, AdditionFlags additionFlags);
    hknpMotionId createMotion(const hknpMotionCinfo& motionCinfo);
    hknpBodyId createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, AdditionFlags additionFlags);

private:
    hkUint8 m_stateBeforeThreadSafetyCheck[0x680];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141250390
hknpBodyId hknpWorld::createDynamicBody(const hknpBodyCinfo& bodyCinfo, const hknpMotionCinfo& motionCinfo,
                                       AdditionMode additionMode, AdditionFlags additionFlags)
{
    const hknpThreadSafetyCheck::ScopedWriteAccess writeAccess(m_threadSafetyCheck);
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
    }

    hknpBodyCinfo bodyCinfoCopy(bodyCinfo);
    bodyCinfoCopy.m_motionId = createMotion(motionCinfo);
    return createBody(bodyCinfoCopy, additionMode, additionFlags);
}
}   // namespace ns_hknpWorld_createDynamicBody
